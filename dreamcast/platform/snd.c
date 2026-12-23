/* Sound channels on the AICA behind the SND_* functions.
 *
 * The game talks to 16 channels: 8-15 play sound effects, 0 plays the movie sound. The functions
 * only note what was asked. A sound thread sends the changes to the AICA about once per frame,
 * decodes the ADPCM samples into 16-bit PCM in sound memory (nothing is lost, and the AICA can
 * change pitch and loop them in hardware), and runs the streams of snd_stream.c.
 *
 * Sound memory (2 MB): 192 KB driver, 64 KB stream rings, 16 KB movie ring while a movie plays,
 * the rest (about 1.77 MB) for samples. The biggest set that the game loads is 340 KB of ADPCM,
 * 1.35 MB decoded. If memory runs out, the sample that was not used for the longest time goes and
 * is decoded again when it is played. */
#include "snd.h"
#include <dc/g2bus.h>
#include <dc/sound/aica_comm.h>
#include <dc/sound/sound.h>
#include <dc/spu.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CHANNELS 16
#define NUM_SAMPLES 192
#define NUM_ALARMS 8
#define TIMER_CLOCK 16756991u             /* channel timers count at half the DS clock */
#define MAX_SAMPLES_AICA 65500u           /* the AICA has 16-bit sample positions */
#define CHUNK 1024                        /* samples decoded in one step */
#define LIVE_RING 8192                    /* samples in the ring for sound that is still written */

enum { FMT_PCM8, FMT_PCM16, FMT_ADPCM };

/* A sample in main memory and its decoded copy. */
typedef struct {
    const u8 *data;                       /* NULL: free entry */
    u32 words;                            /* size at data, including the ADPCM header */
    u32 total, done;                      /* samples, decoded samples */
    u32 addr, capacity;                   /* sound memory */
    u32 stamp;
    s32 value, index;                     /* ADPCM decoder */
    u8 format;
} Sample;

typedef struct {
    /* written by the game with interrupts off */
    const u8 *data;
    u32 loop_start, length;               /* 32-bit words */
    u16 timer;
    u8 format, loop, volume, shift, pan;
    volatile u8 start, stop;
    /* sound thread */
    Sample *sample;
    bool running, live;
    u32 total;                            /* samples */
    float pos;                            /* play position of a one-shot */
    u32 freq, hw_vol, hw_pan;
    u16 freq_timer;
    /* sound that is still written while it plays (movies) */
    u32 live_addr, live_total;
    u32 live_read, live_write, live_last, live_age;
} Channel;

typedef struct {
    void (*func)(void *);
    void *arg;
    u32 tick, period;                     /* 64 CPU clocks of the DS */
    float left;
    int channel;                          /* follows this channel's position, -1: the clock */
    volatile bool on;
} Alarm;

static Channel sChan[NUM_CHANNELS];
static Sample sSample[NUM_SAMPLES];
static Alarm sAlarm[NUM_ALARMS];
static volatile u32 sActive;              /* bit per channel, result of SND_GetChannelStatus */
static mutex_t sLock = MUTEX_INITIALIZER; /* sSample and the thread's side of sChan */
static semaphore_t sWake = SEM_INITIALIZER(0);
static bool sReady;
static u8 sPanFar[65];                    /* 3 dB steps of the far side for each distance from the middle */
static u32 sStamp;
static s16 sChunk[CHUNK] __attribute__((aligned(32)));

/* --- AICA --------------------------------------------------------------------------------------- */

void snd_upload(u32 dst, const void *src, u32 bytes) {
    if (bytes >= 512) {
        dcache_wback_range((uintptr_t)src, bytes);
        if (spu_dma_transfer((void *)src, dst, bytes, 1, NULL, NULL) == 0) return;
    }
    /* Not through the store queues: this thread can interrupt vertex submission. */
    spu_memload(dst, src, bytes);
}

/* The driver reads as many words as the packet says; everything after the pan is unused. */
#define PACKET_WORDS (sizeof(aica_cmd_t) / 4 + 10)

static void send_packet(u32 ch, aica_cmd_t *cmd) {
    cmd->cmd = AICA_CMD_CHAN;
    cmd->timestamp = 0;
    cmd->size = PACKET_WORDS;
    cmd->cmd_id = ch;
    snd_sh4_to_aica(cmd, cmd->size);
}

void snd_chan_start(int ch, u32 addr, u32 type, u32 samples, bool loop, u32 freq, u32 vol, u32 pan, bool delay) {
    AICA_CMDSTR_CHANNEL(tmp, cmd, c);
    c->cmd = AICA_CH_CMD_START | (delay ? AICA_CH_START_DELAY : 0);
    c->base = addr;
    c->type = type;
    c->length = samples;
    c->loop = loop;
    c->loopstart = 0;
    c->loopend = samples;
    c->freq = freq;
    c->vol = vol;
    c->pan = pan;
    send_packet(ch, cmd);
}

void snd_chan_start_sync(u32 mask) {
    AICA_CMDSTR_CHANNEL(tmp, cmd, c);
    memset(c, 0, sizeof(*c));
    c->cmd = AICA_CH_CMD_START | AICA_CH_START_SYNC;
    send_packet(mask, cmd);
}

void snd_chan_update(int ch, u32 freq, u32 vol, u32 pan) {
    AICA_CMDSTR_CHANNEL(tmp, cmd, c);
    memset(c, 0, sizeof(*c));
    c->cmd = AICA_CH_CMD_UPDATE | AICA_CH_UPDATE_SET_FREQ | AICA_CH_UPDATE_SET_VOL | AICA_CH_UPDATE_SET_PAN;
    c->freq = freq;
    c->vol = vol;
    c->pan = pan;
    send_packet(ch, cmd);
}

void snd_chan_stop(int ch) {
    AICA_CMDSTR_CHANNEL(tmp, cmd, c);
    memset(c, 0, sizeof(*c));
    c->cmd = AICA_CH_CMD_STOP;
    send_packet(ch, cmd);
}

/* DS volume (0-127, divider 1 2 4 16) and linear pan to the AICA, which attenuates only the far side. */
static void hw_level(const Channel *c, u32 *vol, u32 *pan) {
    static const u8 shift[4] = { 0, 1, 2, 4 };
    s32 p = c->pan >= 127 ? 128 : c->pan;
    u32 v = c->volume >= 127 ? 128 : c->volume;
    s32 d = p - 64;
    u32 near = 64 + abs(d);
    *vol = (v * near * (u32)(255 * SND_HEADROOM) + (1 << 13)) >> (14 + shift[c->shift & 3]);
    if (d == 0) *pan = 0x80;
    else if (d > 0) *pan = 0x80 + sPanFar[d] * 8;
    else *pan = 0x7f - sPanFar[-d] * 8;
}

static void update_freq(Channel *c) {
    if (c->timer == c->freq_timer) return;
    c->freq_timer = c->timer;
    c->freq = TIMER_CLOCK / (c->timer ? c->timer : 1);
}

/* --- samples ------------------------------------------------------------------------------------- */

static const s16 kImaStep[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88,
    97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660,
    4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818,
    18500, 20350, 22385, 24623, 27086, 29794, 32767 };
static const s8 kImaIndex[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };

static u32 sample_count(u8 format, u32 words) {
    u32 n = format == FMT_ADPCM ? (words ? (words - 1) * 8 : 0) : format == FMT_PCM16 ? words * 2 : words * 4;
    return n > MAX_SAMPLES_AICA ? MAX_SAMPLES_AICA : n;
}

static void clear_active(int ch) {
    int old = irq_disable();
    if (!sChan[ch].start) sActive &= ~(1u << ch);
    irq_restore(old);
}

static void sample_free(Sample *s) {
    for (int i = 0; i < NUM_CHANNELS; i++) {
        Channel *c = &sChan[i];
        if (c->sample != s) continue;
        if (c->running) snd_chan_stop(i);
        c->running = false;
        c->sample = NULL;
        clear_active(i);
    }
    if (s->addr) snd_mem_free(s->addr);
    memset(s, 0, sizeof(*s));
}

/* Enters new sample data. Everything known about the memory it lies in is out of date. */
static Sample *sample_add(const u8 *data, u32 words, u8 format) {
    Sample *slot = NULL, *oldest = NULL;
    const u8 *end = data + words * 4;
    for (int i = 0; i < NUM_SAMPLES; i++) {
        Sample *s = &sSample[i];
        if (s->data && s->data < end && data < s->data + s->words * 4) sample_free(s);
        if (!s->data) { if (!slot) slot = s; }
        else if (!oldest || (s32)(s->stamp - oldest->stamp) < 0) oldest = s;
    }
    if (!slot) { sample_free(oldest); slot = oldest; }
    slot->data = data;
    slot->words = words;
    slot->format = format;
    slot->total = sample_count(format, words);
    slot->stamp = ++sStamp;
    return slot;
}

static bool sample_in_use(const Sample *s) {
    for (int i = 0; i < NUM_CHANNELS; i++)
        if (sChan[i].running && sChan[i].sample == s) return true;
    return false;
}

static bool sample_alloc(Sample *s) {
    u32 size = (s->total * 2 + 4 + 31) & ~31u;
    if (s->addr) return true;
    for (;;) {
        if (snd_mem_available() >= size && (s->addr = snd_mem_malloc(size)) != 0) {
            s->capacity = size;
            s->done = 0;
            return true;
        }
        Sample *victim = NULL;
        for (int i = 0; i < NUM_SAMPLES; i++) {
            Sample *q = &sSample[i];
            if (!q->addr || q == s || sample_in_use(q)) continue;
            if (!victim || (s32)(q->stamp - victim->stamp) < 0) victim = q;
        }
        if (!victim) return false;
        snd_mem_free(victim->addr);
        victim->addr = 0;
        victim->done = 0;
    }
}

/* Decodes one chunk and copies it to sound memory. */
static void sample_decode(Sample *s) {
    u32 n = s->total - s->done, i;
    if (n > CHUNK) n = CHUNK;
    switch (s->format) {
    case FMT_ADPCM: {
        const u8 *src = s->data + 4 + (s->done >> 1);
        s32 value = s->value, index = s->index;
        if (s->done == 0) {
            value = (s16)(s->data[0] | s->data[1] << 8);
            index = s->data[2] & 0x7f;
            if (index > 88) index = 88;
        }
        for (i = 0; i < n; i++) {
            u32 code = (i & 1) ? *src++ >> 4 : *src & 15;
            s32 step = kImaStep[index], diff = step >> 3;
            if (code & 1) diff += step >> 2;
            if (code & 2) diff += step >> 1;
            if (code & 4) diff += step;
            if (code & 8) { value -= diff; if (value < -32767) value = -32767; }
            else { value += diff; if (value > 32767) value = 32767; }
            index += kImaIndex[code & 7];
            if (index < 0) index = 0;
            else if (index > 88) index = 88;
            sChunk[i] = (s16)value;
        }
        s->value = value;
        s->index = index;
        break;
    }
    case FMT_PCM16:
        memcpy(sChunk, s->data + s->done * 2, n * 2);
        break;
    default:
        for (i = 0; i < n; i++) sChunk[i] = (s16)(s->data[s->done + i] << 8);
        break;
    }
    for (i = n; i < CHUNK && (i & 15); i++) sChunk[i] = 0;
    snd_upload(s->addr + s->done * 2, sChunk, ((n * 2) + 31) & ~31u);
    s->done += n;
}

/* Called by the loaders of the game when sample data has arrived in main memory. */
void dc_snd_sample_loaded(const void *data, u32 bytes, u32 format) {
    if (!sReady || !data || bytes < 8) return;
    mutex_lock(&sLock);
    sample_add(data, bytes >> 2, format);
    mutex_unlock(&sLock);
}

/* --- sound that is written while it plays --------------------------------------------------------- */

static void live_copy(Channel *c, u32 count) {
    const s16 *src = (const s16 *)c->data + c->loop_start * 2;
    while (count) {
        u32 n = count > CHUNK ? CHUNK : count;
        for (u32 i = 0; i < n; i++) {
            sChunk[i] = src[c->live_read];
            if (++c->live_read >= c->live_total) c->live_read = 0;
        }
        snd_upload(c->live_addr + c->live_write * 2, sChunk, n * 2);
        c->live_write += n;
        if (c->live_write >= LIVE_RING) c->live_write = 0;
        count -= n;
    }
}

static bool live_start(Channel *c) {
    if (!c->live_addr) c->live_addr = snd_mem_malloc(LIVE_RING * 2);
    if (!c->live_addr) return false;
    c->live_total = c->length * 2;
    c->live_read = c->live_write = c->live_last = c->live_age = 0;
    live_copy(c, CHUNK);
    return c->live_total != 0;
}

/* Keeps the ring 1024-2048 samples ahead of the play position. Returns the samples played since last time. */
static u32 live_tick(Channel *c, int ch, u32 us) {
    c->live_age += us;
    if (c->live_age < 20000) return 0;    /* the driver has not reported the new position yet */
    u32 pos = snd_get_pos(ch) & (LIVE_RING - 1);
    u32 played = (pos - c->live_last) & (LIVE_RING - 1);
    c->live_last = pos;
    u32 ahead = (c->live_write - pos) & (LIVE_RING - 1);
    if (ahead <= CHUNK || ahead > LIVE_RING / 2) live_copy(c, CHUNK);
    return played;
}

/* --- sound thread ----------------------------------------------------------------------------------- */

static void channel_start(Channel *c, int ch) {
    u32 vol, pan;
    c->sample = NULL;
    c->live = false;
    hw_level(c, &vol, &pan);
    c->freq_timer = 0;
    c->freq = TIMER_CLOCK;
    update_freq(c);
    c->hw_vol = vol;
    c->hw_pan = pan;

    Sample *s = NULL;
    for (int i = 0; i < NUM_SAMPLES; i++)
        if (sSample[i].data == c->data && sSample[i].format == c->format) { s = &sSample[i]; break; }
    if (!s && c->loop && c->format == FMT_PCM16) {
        if (!live_start(c)) { clear_active(ch); return; }
        c->live = true;
        c->running = true;
        snd_chan_start(ch, c->live_addr, AICA_SM_16BIT, LIVE_RING, true, c->freq, vol, pan, false);
        return;
    }
    u32 words = c->loop_start + c->length;
    if (!s || s->words < words) s = sample_add(c->data, words, c->format);
    u32 total = sample_count(c->format, words);
    if (total < 2 || !sample_alloc(s)) { clear_active(ch); return; }
    s->stamp = ++sStamp;
    while (s->done < s->total && s->done < 2 * CHUNK) sample_decode(s);
    c->sample = s;
    c->total = total;
    c->pos = 0;
    c->running = true;
    /* All loops of the game cover the whole sample. */
    snd_chan_start(ch, s->addr, AICA_SM_16BIT, total, c->loop != 0, c->freq, vol, pan, false);
}

static void channel_tick(int ch, u32 us) {
    Channel *c = &sChan[ch];
    int old = irq_disable();
    bool start = c->start, stop = c->stop;
    c->start = c->stop = 0;
    irq_restore(old);

    if (stop && c->running) {
        snd_chan_stop(ch);
        c->running = false;
    }
    if (stop && c->live && !start) {
        c->live = false;
        thd_sleep(5);                     /* until the driver has stopped the channel */
        snd_mem_free(c->live_addr);
        c->live_addr = 0;
    }
    if (start) {
        channel_start(c, ch);
        return;
    }
    if (!c->running) return;

    u32 freq = c->freq, vol, pan;
    update_freq(c);
    hw_level(c, &vol, &pan);
    if (freq != c->freq || vol != c->hw_vol || pan != c->hw_pan) {
        c->hw_vol = vol;
        c->hw_pan = pan;
        snd_chan_update(ch, c->freq, vol, pan);
    }
    if (c->live) return;
    c->pos += freq * (us * 1e-6f);
    Sample *s = c->sample;
    while (s->done < s->total && s->done < c->pos + 2 * CHUNK) sample_decode(s);
    if (!c->loop && c->pos >= c->total + freq * 0.012f) {
        c->running = false;
        clear_active(ch);
    }
}

static void alarms_tick(u32 us) {
    for (int i = 0; i < NUM_CHANNELS; i++) {
        Channel *c = &sChan[i];
        u32 played = c->running && c->live ? live_tick(c, i, us) : 0;
        if (!played) continue;
        for (int k = 0; k < NUM_ALARMS; k++)
            if (sAlarm[k].on && sAlarm[k].channel == i) sAlarm[k].left -= played * (float)c->timer * (2.0f / 64.0f);
    }
    for (int k = 0; k < NUM_ALARMS; k++) {
        Alarm *a = &sAlarm[k];
        if (!a->on) continue;
        if (a->channel < 0) a->left -= us * 0.52365597f;
        while (a->on && a->left <= 0) {
            void (*func)(void *) = a->func;
            if (a->period) a->left += a->period; else a->on = false;
            if (func) func(a->arg);
        }
    }
}

static void *sound_thread(void *arg) {
    (void)arg;
    u32 last = (u32)timer_us_gettime64();
    for (;;) {
        sem_wait_timed(&sWake, 8);
        u32 now = (u32)timer_us_gettime64(), us = now - last;
        last = now;
        mutex_lock(&sLock);
        for (int i = 0; i < NUM_CHANNELS; i++) channel_tick(i, us);
        /* One chunk per pass ahead of time, so that the first use of a sample is cheap. */
        for (int i = 0; i < NUM_SAMPLES; i++) {
            Sample *s = &sSample[i];
            if (!s->data || s->done >= s->total) continue;
            if (!s->addr && snd_mem_available() < s->total * 2 + 256 * 1024) continue;
            if (sample_alloc(s)) sample_decode(s);
            break;
        }
        alarms_tick(us);
        mutex_unlock(&sLock);
        dcs_tick();
    }
    return NULL;
}

void snd_init_dc(void) {
    if (sReady) return;
    snd_init();
    for (int d = 0; d <= 64; d++) {
        float far = (64 - d) / (float)(64 + d);
        s32 n = far > 0 ? (s32)(-20.0f / 3.0f * log10f(far) + 0.5f) : 15;
        sPanFar[d] = n > 15 ? 15 : n;
    }
    for (int i = 0; i < NUM_CHANNELS; i++) { sChan[i].timer = 0x400; sChan[i].pan = 64; }
    if (!dcs_setup()) dbglog(DBG_ERROR, "sound: no memory for the streams\n");
    sReady = true;
    static const kthread_attr_t attr = { .stack_size = 16 * 1024, .prio = 2, .label = "sound", .create_detached = true };
    thd_create_ex(&attr, sound_thread, NULL);
}

/* Silences the whole chip through its master volume; everything goes on behind it. */
void snd_mute(bool on) { spu_master_mixer(on ? 0 : 15, 1); }

/* No more accesses to the memory of the game, before a restart. */
void snd_halt(void) {
    snd_mute(true);
    if (sReady) mutex_lock(&sLock);
}

/* Optional: called once per frame, sends the changes of the frame at once. */
void snd_vblank(void) {
    if (sReady && sem_count(&sWake) == 0) sem_signal(&sWake);
}

/* --- SND_* -------------------------------------------------------------------------------------------- */

void SND_Init(void) { snd_init_dc(); }

/* The channels need no reservation: music does not use them here. */
void SND_LockChannel(s32 mask, s32 flags) { (void)mask; (void)flags; }
void SND_UnlockChannel(s32 mask, s32 flags) { (void)mask; (void)flags; }

/* Commands take effect at the next pass of the sound thread, in at most 8 ms. */
BOOL SND_FlushCommand(u32 flags) { (void)flags; return TRUE; }

/* loop: 1 repeats, 2 plays once. loopStart, len: 32-bit words. As in the original driver only the
 * low byte of the volume counts here; the divider comes from its own argument. */
void SND_SetupChannelPcm(u32 ch, u32 format, u32 data, u32 loop, u32 loopStart, u32 len, u32 volume, u32 shift,
                         u32 timer, u32 pan) {
    Channel *c = &sChan[ch & 15];
    int old = irq_disable();
    c->data = (const u8 *)data;
    c->format = format;
    c->loop = loop == 1;
    c->loop_start = loopStart;
    c->length = len;
    c->volume = volume & 0x7f;
    c->shift = shift & 3;
    c->timer = timer;
    c->pan = pan & 0x7f;
    irq_restore(old);
}

void SND_StartTimer(s32 chMask, s32 capMask, s32 alarmMask, s32 flags) {
    (void)capMask; (void)flags;
    int old = irq_disable(), first = -1;
    for (int i = 0; i < NUM_CHANNELS; i++) {
        if (!(chMask >> i & 1)) continue;
        if (first < 0) first = i;
        sChan[i].start = 1;
        sChan[i].stop = 1;
    }
    sActive |= chMask & 0xffff;
    for (int k = 0; k < NUM_ALARMS; k++) {
        if (!(alarmMask >> k & 1)) continue;
        /* An alarm started together with a looped channel counts what that channel has played. */
        sAlarm[k].channel = first >= 0 && sChan[first].loop ? first : -1;
        sAlarm[k].left = sAlarm[k].tick;
        sAlarm[k].on = true;
    }
    irq_restore(old);
}

void SND_StopTimer(u32 chMask, u32 capMask, u32 alarmMask, u32 flags) {
    (void)capMask; (void)flags;
    int old = irq_disable();
    for (int i = 0; i < NUM_CHANNELS; i++) {
        if (!(chMask >> i & 1)) continue;
        sChan[i].start = 0;
        sChan[i].stop = 1;
    }
    sActive &= ~chMask;
    for (int k = 0; k < NUM_ALARMS; k++)
        if (alarmMask >> k & 1) sAlarm[k].on = false;
    irq_restore(old);
}

void SND_SetupAlarm(u32 no, u32 tick, u32 period, u32 func, u32 arg) {
    Alarm *a = &sAlarm[no & (NUM_ALARMS - 1)];
    int old = irq_disable();
    a->on = false;
    a->func = (void (*)(void *))func;
    a->arg = (void *)arg;
    a->tick = tick;
    a->period = period;
    irq_restore(old);
}

void SND_SetChannelTimer(s32 mask, s32 timer) {
    for (int i = 0; i < NUM_CHANNELS; i++)
        if (mask >> i & 1) sChan[i].timer = timer;
}

void SND_SetChannelVolume(s32 mask, s32 volume, s32 shift) {
    int old = irq_disable();
    for (int i = 0; i < NUM_CHANNELS; i++)
        if (mask >> i & 1) { sChan[i].volume = volume & 0x7f; sChan[i].shift = shift & 3; }
    irq_restore(old);
}

void SND_SetChannelPan(s32 mask, s32 pan) {
    for (int i = 0; i < NUM_CHANNELS; i++)
        if (mask >> i & 1) sChan[i].pan = pan & 0x7f;
}

s32 SND_GetChannelStatus(void) { return sActive; }

/* 0.1 dB to volume and divider, with the original table. */
u16 SND_CalcChannelVolume(s32 db) {
    if (db < -723) db = -723;
    else if (db > 0) db = 0;
    u32 shift = db < -240 ? 3 : db < -120 ? 2 : db < -60 ? 1 : 0;
    return shift << 8 | sVolumeTable_snd_util[db + 723];
}
