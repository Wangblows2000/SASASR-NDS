/* Streamed sound: two stereo streams from disc to the AICA.
 *
 * Files are .dcs files written by dreamcast/tools/convert_audio.py: a 2 KB header, then the two
 * channels in alternating groups of 32 bytes, as AICA 4-bit ADPCM or signed 8-bit PCM. Loop points
 * lie on group boundaries. At the loop end the ADPCM decoder has the same state as at the loop
 * start (the converter takes care of it), so the data can simply continue there.
 *
 * A reader thread keeps 128 KB per stream in main memory (3 s of music), which covers the time in
 * which the game reads its own files. The sound thread moves the data on to rings of 16 KB per
 * channel in sound memory, 0.7 s, that two AICA channels play in an endless loop. */
#include "snd.h"
#include <dc/sound/aica_comm.h>
#include <dc/sound/sound.h>
#include <dc/spu.h>
#include <kos/fs.h>
#include <stdio.h>
#include <string.h>

#define MAIN_RING (128 * 1024)            /* bytes, both channels */
#define AICA_RING (16 * 1024)             /* bytes per channel */
#define READ_SIZE (16 * 1024)
#define PRIME_SIZE (48 * 1024)            /* data needed before the start */
#define GROUP 32
#define MAX_COPY 4096                     /* bytes per channel in one pass */

enum { CODEC_ADPCM, CODEC_PCM8 };

typedef struct {
    char magic[4];                        /* "DCS1" */
    u8 codec, channels;
    u16 rate;
    u32 samples;                          /* per channel */
    u32 loop_start, loop_end;             /* samples, loop_end 0: plays once */
    u32 gain;                             /* 16.16, volume of a full-scale sample in the original mix */
    u32 data_offset;
} Header;

typedef struct {
    /* request, written by the game with interrupts off */
    char name[24];
    u32 start_ms;
    volatile u32 request;                 /* counts the requests */
    volatile bool wanted, hold;
    volatile float vol[2];
    /* reader thread */
    file_t fd;
    u32 file_pos, end_pos, loop_pos;      /* in the data, bytes; loop_pos ~0: no loop */
    volatile u32 loaded;                  /* request that hdr and the ring belong to */
    volatile bool ready, eof, failed;
    Header hdr;
    volatile u32 written;                 /* ring counters, bytes since the start */
    /* sound thread */
    volatile u32 taken;
    volatile u32 playing;                 /* request that the AICA channels play, 0: none */
    volatile u32 played;                  /* samples */
    u32 aica[2], aica_write, last_pos, age_us, last_us;
    u32 silence;                          /* bytes of silence written after the end */
    bool starved;
    u32 hw_freq, hw_vol[2];
    u8 *ring;
} Stream;

static Stream sStream[SND_NUM_STREAMS];
static u8 sRing[SND_NUM_STREAMS][MAIN_RING] __attribute__((aligned(32)));
static u32 sSplit[2][MAX_COPY / 4] __attribute__((aligned(32)));
static semaphore_t sReaderWake = SEM_INITIALIZER(0);

const char *snd_music_dir = "/cd/music";

static u32 group_samples(const Stream *s) { return s->hdr.codec == CODEC_ADPCM ? 2 * GROUP : GROUP; }

/* --- reader thread ------------------------------------------------------------------------------- */

static bool open_stream(Stream *s, const char *name, u32 start_ms) {
    char path[96];
    snprintf(path, sizeof(path), "%s/%s.dcs", snd_music_dir, name);
    s->fd = fs_open(path, O_RDONLY);
    if (s->fd == FILEHND_INVALID) {
        dbglog(DBG_WARNING, "sound: %s not found\n", path);
        return false;
    }
    Header *h = &s->hdr;
    if (fs_read(s->fd, h, sizeof(*h)) != (ssize_t)sizeof(*h) || memcmp(h->magic, "DCS1", 4) != 0 ||
        h->channels != 2 || h->codec > CODEC_PCM8 || h->rate == 0) {
        dbglog(DBG_WARNING, "sound: %s is not a stream\n", path);
        return false;
    }
    u32 per_group = group_samples(s);
    s->end_pos = (h->samples + per_group - 1) / per_group * (2 * GROUP);
    s->loop_pos = ~0u;
    if (h->loop_end) {
        s->end_pos = h->loop_end / per_group * (2 * GROUP);
        s->loop_pos = h->loop_start / per_group * (2 * GROUP);
    }
    /* Only PCM can start in the middle: ADPCM needs the decoder state. */
    u32 first = h->codec == CODEC_PCM8 ? start_ms * (h->rate / 100) / 10 / per_group : 0;
    s->file_pos = first * (2 * GROUP) < s->end_pos ? first * (2 * GROUP) : 0;
    s->played = s->file_pos / (2 * GROUP) * per_group;
    return fs_seek(s->fd, h->data_offset + s->file_pos, SEEK_SET) >= 0;
}

static void close_stream(Stream *s) {
    if (s->fd != FILEHND_INVALID) fs_close(s->fd);
    s->fd = FILEHND_INVALID;
}

/* Reads one block. Returns false when there is nothing to do. */
static bool reader_step(Stream *s) {
    u32 request = s->request;
    if (s->loaded != request) {
        if (s->playing) return false;     /* the sound thread still uses the ring; it stops soon */
        char name[sizeof(s->name)];
        int old = irq_disable();
        bool wanted = s->wanted;
        u32 start_ms = s->start_ms;
        memcpy(name, s->name, sizeof(name));
        request = s->request;
        irq_restore(old);
        s->ready = false;
        close_stream(s);
        s->written = s->taken = 0;
        s->eof = s->failed = false;
        if (wanted && !open_stream(s, name, start_ms)) {
            close_stream(s);
            s->failed = true;
        }
        s->loaded = request;
        return true;
    }
    if (s->fd == FILEHND_INVALID || s->eof) return false;
    u32 fill = s->written - s->taken;
    if (fill >= PRIME_SIZE) s->ready = true;
    if (MAIN_RING - fill < READ_SIZE) return false;

    u32 offset = s->written & (MAIN_RING - 1), size = READ_SIZE;
    if (size > MAIN_RING - offset) size = MAIN_RING - offset;
    /* Keep the reads on sector boundaries. */
    if (s->file_pos & 2047) size = 2048 - (s->file_pos & 2047);
    if (size > MAIN_RING - offset) size = MAIN_RING - offset;
    if (size > s->end_pos - s->file_pos) size = s->end_pos - s->file_pos;
    ssize_t got = size ? fs_read(s->fd, s->ring + offset, size) : 0;
    if (got > 0) {
        got &= ~(2 * GROUP - 1);
        s->file_pos += got;
        s->written += got;
    }
    if (got <= 0) {
        if (size) dbglog(DBG_WARNING, "sound: read error in %s\n", s->name);
        s->eof = s->ready = true;
    } else if (s->file_pos >= s->end_pos) {
        if (s->loop_pos == ~0u) {
            s->eof = s->ready = true;
        } else {
            s->file_pos = s->loop_pos;
            fs_seek(s->fd, s->hdr.data_offset + s->loop_pos, SEEK_SET);
        }
    }
    return true;
}

static void *reader_thread(void *arg) {
    (void)arg;
    for (;;) {
        bool busy = false;
        for (int i = 0; i < SND_NUM_STREAMS; i++) busy |= reader_step(&sStream[i]);
        if (!busy) sem_wait_timed(&sReaderWake, 20);
    }
    return NULL;
}

/* --- sound thread ----------------------------------------------------------------------------------- */

/* Moves up to `bytes` per channel into the AICA rings. */
static u32 feed(Stream *s, u32 bytes) {
    u32 have = (s->written - s->taken) / 2, n;
    if (bytes > MAX_COPY) bytes = MAX_COPY;
    if (bytes > AICA_RING - s->aica_write) bytes = AICA_RING - s->aica_write;
    n = bytes < have ? bytes : have;
    if (n) {
        const u32 *src = (const u32 *)(s->ring + (s->taken & (MAIN_RING - 1)));
        const u32 *end = (const u32 *)(s->ring + MAIN_RING);
        u32 *l = sSplit[0], *r = sSplit[1];
        for (u32 i = 0; i < n; i += GROUP) {
            for (int k = 0; k < 8; k++) *l++ = src[k];
            for (int k = 8; k < 16; k++) *r++ = src[k];
            src += 16;
            if (src >= end) src = (const u32 *)s->ring;
        }
        s->taken += 2 * n;
    } else if (s->eof) {
        /* Silence: for ADPCM the codes +0 and -0 in turn, which let the step size fall. */
        n = bytes;
        memset(sSplit[0], s->hdr.codec == CODEC_ADPCM ? 0x80 : 0, n);
        memcpy(sSplit[1], sSplit[0], n);
    } else {
        return 0;
    }
    snd_upload(s->aica[0] + s->aica_write, sSplit[0], n);
    snd_upload(s->aica[1] + s->aica_write, sSplit[1], n);
    s->aica_write = (s->aica_write + n) & (AICA_RING - 1);
    return n;
}

static void set_level(Stream *s, int slot, bool force) {
    bool quiet = s->hold || s->starved;
    u32 freq = quiet ? SND_FREQ_HOLD : s->hdr.rate;
    for (int i = 0; i < 2; i++) {
        float v = s->vol[i] * s->hdr.gain * (SND_HEADROOM * 255.0f / 65536.0f) + 0.5f;
        u32 vol = quiet ? 0 : v > 255 ? 255 : (u32)v;
        if (!force && vol == s->hw_vol[i] && freq == s->hw_freq) continue;
        s->hw_vol[i] = vol;
        if (!force) snd_chan_update(SND_AICA_STREAM + slot * 2 + i, freq, vol, i ? 255 : 0);
    }
    s->hw_freq = freq;
}

static void stream_start(Stream *s, int slot) {
    int ch = SND_AICA_STREAM + slot * 2;
    u32 ring_samples = AICA_RING / GROUP * group_samples(s);
    u32 type = s->hdr.codec == CODEC_ADPCM ? AICA_SM_ADPCM_LS : AICA_SM_8BIT;
    s->aica_write = s->last_pos = s->age_us = s->silence = 0;
    s->starved = false;
    s->playing = s->loaded;               /* from here on the reader leaves the ring alone */
    for (u32 filled = 0; filled < AICA_RING / 2;) {
        u32 n = feed(s, AICA_RING / 2 - filled);
        if (!n) break;
        filled += n;
    }
    set_level(s, slot, true);
    snd_sh4_to_aica_stop();
    for (int i = 0; i < 2; i++)
        snd_chan_start(ch + i, s->aica[i], type, ring_samples, true, s->hw_freq, s->hw_vol[i], i ? 255 : 0, true);
    snd_chan_start_sync(3u << ch);
    snd_sh4_to_aica_start();
}

static void stream_tick(Stream *s, int slot, u32 us) {
    int ch = SND_AICA_STREAM + slot * 2;
    if (s->playing && s->playing != s->request) {
        snd_chan_stop(ch);
        snd_chan_stop(ch + 1);
        s->playing = 0;
        sem_signal(&sReaderWake);
        return;
    }
    if (!s->playing) {
        if (s->wanted && s->ready && s->loaded == s->request) stream_start(s, slot);
        else if (s->wanted && s->failed && s->loaded == s->request) s->wanted = false;
        return;
    }
    s->age_us += us;
    if (s->age_us < 20000) return;        /* the driver has not reported the new position yet */
    u32 per_group = group_samples(s), ring_samples = AICA_RING / GROUP * per_group;
    u32 pos = snd_get_pos(ch) & (ring_samples - 1);
    s->played += (pos - s->last_pos) & (ring_samples - 1);
    s->last_pos = pos;

    /* Room up to one group behind the play position. */
    u32 play_byte = pos / per_group * GROUP;
    u32 room = (play_byte - s->aica_write - GROUP) & (AICA_RING - 1);
    u32 ahead = AICA_RING - GROUP - room;
    if (s->starved && (s->eof || s->written - s->taken >= PRIME_SIZE)) s->starved = false;
    if (room >= 1024) {
        u32 n = feed(s, room & ~1023u);
        ahead += n;
        if (n == 0 && ahead < 1024) s->starved = true;   /* slow down until the disc has delivered */
        sem_signal(&sReaderWake);
    }
    set_level(s, slot, false);

    if (s->eof && s->loop_pos == ~0u && s->played >= s->hdr.samples) {
        int old = irq_disable();
        if (s->playing == s->request) {
            s->wanted = false;
            if (++s->request == 0) s->request = 1;
        }
        irq_restore(old);
    }
}

void dcs_tick(void) {
    static u32 last;
    u32 now = (u32)timer_us_gettime64();
    for (int i = 0; i < SND_NUM_STREAMS; i++)
        if (sStream[i].ring) stream_tick(&sStream[i], i, now - last);
    last = now;
}

/* --- interface ------------------------------------------------------------------------------------------ */

bool dcs_setup(void) {
    for (int i = 0; i < SND_NUM_STREAMS; i++) {
        Stream *s = &sStream[i];
        s->fd = FILEHND_INVALID;
        s->vol[0] = s->vol[1] = 1.0f;
        for (int k = 0; k < 2; k++) {
            s->aica[k] = snd_mem_malloc(AICA_RING);
            if (!s->aica[k]) return false;
        }
        s->ring = sRing[i];
    }
    static const kthread_attr_t attr = { .stack_size = 16 * 1024, .prio = 5, .label = "music", .create_detached = true };
    return thd_create_ex(&attr, reader_thread, NULL) != NULL;
}

void dcs_play(int slot, const char *name, u32 start_ms) {
    Stream *s = &sStream[slot];
    int old = irq_disable();
    strncpy(s->name, name, sizeof(s->name) - 1);
    s->start_ms = start_ms;
    s->hold = false;
    s->wanted = true;
    s->played = 0;
    if (++s->request == 0) s->request = 1;
    irq_restore(old);
    sem_signal(&sReaderWake);
}

void dcs_halt(int slot) {
    Stream *s = &sStream[slot];
    int old = irq_disable();
    if (s->wanted) {
        s->wanted = false;
        if (++s->request == 0) s->request = 1;
    }
    irq_restore(old);
}

/* The AICA cannot continue ADPCM in the middle, so a paused stream runs on silently at 1/256 of its
 * speed, as the original pause did (tempo ratio 1/256, volume 0). */
void dcs_hold(int slot, bool on) { sStream[slot].hold = on; }

void dcs_volume(int slot, float left, float right) {
    sStream[slot].vol[0] = left;
    sStream[slot].vol[1] = right;
}

bool dcs_active(int slot) { return sStream[slot].wanted; }

/* Splits off the seconds first, to stay within 32 bits. */
static u32 to_ms(u32 samples, u32 rate) {
    u32 sec = samples / rate;
    return sec * 1000 + (samples - sec * rate) * 1000 / rate;
}

u32 dcs_pos_ms(int slot) {
    Stream *s = &sStream[slot];
    if (!s->playing || s->playing != s->request || !s->hdr.rate) return 0;
    return to_ms(s->played, s->hdr.rate);
}

u32 dcs_length_ms(int slot) {
    Stream *s = &sStream[slot];
    if (s->loaded != s->request || !s->hdr.rate) return 0;
    return to_ms(s->hdr.samples, s->hdr.rate);
}
