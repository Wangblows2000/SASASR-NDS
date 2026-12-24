/* Movies: .dcm files written by dreamcast/tools/convert_movie.py.
 *
 * A picture is six VQ textures of 128 x 64 (YUV, one code book each), so showing it is a copy of
 * 24 KB to video memory and six quads. The sound is 16-bit PCM. In the file the sound of each
 * picture comes right before it, in whole sectors, so everything is read in order.
 *
 * A reader thread keeps one second in main memory. The rest runs in the main thread, once per screen
 * frame: it copies sound to a ring that an AICA channel plays in a loop, takes the time from the play
 * position of that channel, and draws the picture that belongs to it. If the disc is late, the ring
 * runs out into silence and the clock stops; both go on when half of the buffer is full again. */
#include "dc_movie.h"
#include "gfx3d.h"
#include "snd.h"
#include <dc/sound/aica_comm.h>
#include <dc/sound/sound.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void OS_WaitVBlankIntr(void);

#define SECTOR 2048
#define WIDTH 256
#define HEIGHT 192
#define TILE_W 128
#define TILE_H 64
#define TILES 6
#define TILE_BYTES (2048 + TILE_W * TILE_H / 4)
#define PICTURE_BYTES (TILES * TILE_BYTES)
#define SOUND_BYTES (3 * SECTOR)            /* most sound that belongs to one picture */
#define SLOT_BYTES (SOUND_BYTES + PICTURE_BYTES)
#define SLOTS 16                            /* 480 KB, 1.07 s */
#define CHANNEL 20                          /* after the channels of the music streams */
#define RING 16384u                         /* samples, 0.51 s */
#define AHEAD 8192u                         /* samples kept in the ring before the play position */
#define COPY 1024u                          /* samples in one copy */
#define LEVEL 96                            /* channel volume of the original (127 of 128, centre), as snd.c */
#define SOUND_LEFT 1024u                    /* samples; a ring with less and no new data stops the clock */
#define SETTLE 30000                        /* the driver reports a new channel's position after this time */
#define PICTURE_LEAD 40000                  /* from here to the middle of the scan-out two frames later */
#define HALF_FRAME 8000                     /* half a screen frame */

typedef struct {
    char magic[4];                          /* "DCM1" */
    u16 width, height;
    u32 frames, rate_num, rate_den;         /* pictures per second */
    u32 sample_rate, samples;
    u32 gain;                               /* 16.16, level of a full-scale sample in the original output */
    u32 picture_bytes;
} Header;

DcMovieStats dc_movie_stats;

static struct {
    Header hdr;
    DcFile file;
    /* reader; both counters only grow */
    kthread_t *reader;
    semaphore_t room;
    u8 *slots;
    volatile u32 loaded;                    /* pictures read so far */
    u32 released;                           /* pictures no longer needed */
    volatile bool eof, quit;
    /* picture */
    pvr_ptr_t vram[2];
    pvr_poly_hdr_t poly[2][TILES];
    u32 buffer;                             /* texture set on the screen */
    s32 shown;
    u32 shown_at;                           /* dc_vblank_count */
    /* sound */
    u32 ring;                               /* address in sound memory, 0: silent movie */
    u32 vol;
    u32 sound_frame, sound_pos;             /* next sound to copy: picture and byte in its sound */
    u32 base;                               /* samples before the start of the channel */
    u32 fed, played, last_pos;              /* samples since then; position in the ring */
    bool playing;                           /* channel and clock run */
    /* clock, microseconds */
    s64 clock, length;
    u64 last_time, start_time;
} m;

static u32 sound_sector(u32 frame) {        /* sectors of sound before this picture */
    u64 bytes = (u64)frame * m.hdr.sample_rate * 2 * m.hdr.rate_den;
    u32 per = m.hdr.rate_num * SECTOR;
    return (u32)((bytes + per - 1) / per);
}
static u32 sound_size(u32 frame) { return (sound_sector(frame + 1) - sound_sector(frame)) * SECTOR; }
static u8 *slot_of(u32 frame) { return m.slots + (frame % SLOTS) * SLOT_BYTES; }
static u8 *sound_of(u32 frame) { return slot_of(frame) + SOUND_BYTES - sound_size(frame); }
static s64 frame_time(u32 frame) { return (s64)frame * 1000000 * m.hdr.rate_den / m.hdr.rate_num; }

/* --- reader --------------------------------------------------------------------------------------- */

static void *reader_thread(void *arg) {
    (void)arg;
    while (m.loaded < m.hdr.frames) {
        sem_wait(&m.room);
        if (m.quit) break;
        u8 *dst = sound_of(m.loaded);
        u32 size = sound_size(m.loaded) + PICTURE_BYTES;
        if (dc_file_read(&m.file, dst, size) != size) {
            dbglog(DBG_WARNING, "movie: file ends at picture %lu\n", m.loaded);
            break;
        }
        m.loaded++;
    }
    m.eof = true;
    return NULL;
}

/* Gives back the slots whose sound and picture are both used. */
static void release(void) {
    u32 used = (u32)(m.shown + 1);
    if (m.ring && m.sound_frame < used) used = m.sound_frame;
    while (m.released < used) {
        m.released++;
        sem_signal(&m.room);
    }
}

static bool buffered(u32 frames) { return m.eof || m.loaded - m.released >= frames; }

/* --- sound -------------------------------------------------------------------------------------------- */

/* Copies COPY samples to the ring. FALSE when the disc has not delivered them yet. */
static bool feed(void) {
    static s16 silence[COPY] __attribute__((aligned(32)));
    const void *src = silence;
    bool data = m.sound_frame < m.loaded;
    if (data) src = sound_of(m.sound_frame) + m.sound_pos;
    else if (!m.eof) return false;
    snd_upload(m.ring + m.fed % RING * 2, src, COPY * 2);
    m.fed += COPY;
    m.sound_pos += COPY * 2;                /* the sound of a picture is a multiple of this */
    if (data && m.sound_pos >= sound_size(m.sound_frame)) {
        m.sound_frame++;
        m.sound_pos = 0;
    }
    return true;
}

static void start(void) {
    if (m.ring) {
        m.fed = m.played = m.last_pos = 0;
        while (m.fed < AHEAD && feed()) {}
        snd_chan_start(CHANNEL, m.ring, AICA_SM_16BIT, RING, true, m.hdr.sample_rate, m.vol, 0x80, false);
    }
    m.start_time = m.last_time = timer_us_gettime64();
    m.playing = true;
}

static void stop(void) {
    if (m.ring && m.playing) snd_chan_stop(CHANNEL);
    m.playing = false;
}

/* The disc is late: go on after the last sound that arrived. */
static void pause_for_disc(void) {
    stop();
    dc_movie_stats.waits++;
    if (!m.ring) return;
    m.base += m.fed;
    m.clock = (s64)m.base * 1000000 / m.hdr.sample_rate;
}

/* Moves the clock on. It follows the CPU timer and is pulled to the position of the sound, which the
 * driver reports in steps. */
static void run(void) {
    u64 now = timer_us_gettime64();
    m.clock += now - m.last_time;
    m.last_time = now;
    if (!m.ring) {
        if (!m.eof && m.clock > frame_time(m.loaded)) pause_for_disc();
        return;
    }
    if (now - m.start_time > SETTLE) {
        u32 pos = snd_get_pos(CHANNEL) % RING;
        m.played += (pos - m.last_pos) % RING;
        m.last_pos = pos;
        s64 heard = (s64)(m.base + m.played) * 1000000 / m.hdr.sample_rate;
        s32 drift = (s32)(heard - m.clock);
        if (abs(drift) > dc_movie_stats.maxDrift) dc_movie_stats.maxDrift = abs(drift);
        m.clock += abs(drift) > 50000 ? drift : drift / 32;
    }
    while (m.fed - m.played < AHEAD && feed()) {}
    if (m.fed - m.played < SOUND_LEFT) pause_for_disc();
}

/* --- picture ------------------------------------------------------------------------------------------- */

static void compile_headers(void) {
    pvr_poly_cxt_t cxt;
    for (int b = 0; b < 2; b++) {
        for (int t = 0; t < TILES; t++) {
            pvr_poly_cxt_txr(&cxt, PVR_LIST_OP_POLY, PVR_TXRFMT_YUV422 | PVR_TXRFMT_VQ_ENABLE | PVR_TXRFMT_TWIDDLED,
                             TILE_W, TILE_H, (u8 *)m.vram[b] + t * TILE_BYTES, PVR_FILTER_BILINEAR);
            cxt.gen.culling = PVR_CULLING_NONE;
            cxt.gen.fog_type = PVR_FOG_DISABLE;
            cxt.txr.env = PVR_TXRENV_REPLACE;
            cxt.txr.uv_clamp = PVR_UVCLAMP_UV;
            pvr_poly_compile(&m.poly[b][t], &cxt);
        }
    }
}

static void draw(void) {
    const float w = 640.0f * TILE_W / WIDTH, h = 480.0f * TILE_H / HEIGHT;
    dc_frame_begin();
    u8 *p = gfx_out[GL_OP].p;
    for (int t = 0; t < TILES; t++) {
        memcpy(p, &m.poly[m.buffer][t], 32);
        p += 32;
        for (int k = 0; k < 4; k++, p += 32) {
            pvr_vertex_t v = {
                .flags = k == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX,
                .x = (t % 2 + k / 2) * w, .y = GFX_TOP + (t / 2 + 1 - k % 2) * h, .z = 0.5f,
                .u = k / 2, .v = 1 - k % 2, .argb = 0xffffffff,
            };
            memcpy(p, &v, 32);
        }
    }
    gfx_out[GL_OP].p = p;
}

/* Chooses the picture for the clock and brings it to video memory. A picture stays for a whole number
 * of screen frames, normally always the same; it changes half a screen frame early or late rather than
 * after a different number, so that motion stays even while sound and screen slowly drift apart. */
static void choose(void) {
    bool full = dc_vblank_count - m.shown_at >= (60 * m.hdr.rate_den + m.hdr.rate_num / 2) / m.hdr.rate_num;
    s64 time = m.clock + PICTURE_LEAD + (full ? HALF_FRAME : -HALF_FRAME);
    s32 due = (s32)(time * m.hdr.rate_num / ((s64)m.hdr.rate_den * 1000000));
    if (due >= (s32)m.loaded) due = m.loaded - 1;
    if (due <= m.shown) return;
    m.buffer ^= 1;
    pvr_txr_load(slot_of(due) + SOUND_BYTES, m.vram[m.buffer], PICTURE_BYTES);
    dc_movie_stats.shown++;
    dc_movie_stats.dropped += due - m.shown - 1;
    m.shown = due;
    m.shown_at = dc_vblank_count;
}

/* --- interface --------------------------------------------------------------------------------------------- */

static bool open_file(const char *path) {
    char name[96];
    const char *dot = strrchr(path, '.');
    int n = dot ? dot - path : (int)strlen(path);
    snprintf(name, sizeof(name), "%.*s.dcm", n, path);
    if (!dc_file_open(&m.file, name)) {
        dbglog(DBG_WARNING, "movie: %s not found\n", name);
        return false;
    }
    static u8 sector[SECTOR] __attribute__((aligned(32)));
    bool ok = dc_file_read(&m.file, sector, SECTOR) == SECTOR;
    memcpy(&m.hdr, sector, sizeof(m.hdr));
    ok = ok && memcmp(m.hdr.magic, "DCM1", 4) == 0 && m.hdr.width == WIDTH && m.hdr.height == HEIGHT &&
         m.hdr.picture_bytes == PICTURE_BYTES && m.hdr.frames && m.hdr.rate_num && m.hdr.rate_den && m.hdr.sample_rate;
    if (ok && sound_sector(1) * SECTOR > SOUND_BYTES) ok = false;   /* the first picture has the most */
    if (!ok) dbglog(DBG_WARNING, "movie: %s is not a movie for this program\n", name);
    return ok;
}

s32 dc_movie_open(const char *path) {
    memset(&m, 0, sizeof(m));
    memset(&dc_movie_stats, 0, sizeof(dc_movie_stats));
    m.shown = -1;
    sem_init(&m.room, SLOTS);
    if (!open_file(path)) goto fail;
    m.slots = memalign(32, SLOTS * SLOT_BYTES);
    m.vram[0] = pvr_mem_malloc(PICTURE_BYTES);
    m.vram[1] = pvr_mem_malloc(PICTURE_BYTES);
    if (!m.slots || !m.vram[0] || !m.vram[1]) {
        dbglog(DBG_WARNING, "movie: no memory\n");
        goto fail;
    }
    m.ring = snd_mem_malloc(RING * 2);
    if (!m.ring) dbglog(DBG_WARNING, "movie: no sound memory\n");
    m.vol = ((u64)m.hdr.gain * LEVEL + 0x8000) >> 16;
    if (m.vol > 255) m.vol = 255;
    m.length = frame_time(m.hdr.frames);
    compile_headers();
    static const kthread_attr_t attr = { .stack_size = 8 * 1024, .prio = 5, .label = "movie" };
    m.reader = thd_create_ex(&attr, reader_thread, NULL);
    if (!m.reader) goto fail;
    while (!buffered(SLOTS / 2)) {
        if (dc_disc_trouble() != DISC_OK) OS_WaitVBlankIntr();      /* shows the message */
        else thd_sleep(5);
    }
    if (m.loaded == 0) goto fail;
    dc_movie_stats.minBuffered = SLOTS;
    return m.hdr.frames;
fail:
    dc_movie_close();
    return 0;
}

s32 dc_movie_frame(void) {
    if (m.clock >= m.length || (m.eof && m.clock >= frame_time(m.loaded))) return -1;
    if (m.playing) run();
    else if (buffered(SLOTS / 2)) start();
    choose();
    release();
    if (!m.eof && m.loaded - m.released < dc_movie_stats.minBuffered)
        dc_movie_stats.minBuffered = m.loaded - m.released;
    draw();
    dc_movie_stats.vblanks++;
    OS_WaitVBlankIntr();
    return m.shown;
}

bool dc_movie_is_open(void) { return m.reader != NULL; }

void dc_movie_close(void) {
    stop();
    if (m.reader) {
        m.quit = true;
        sem_signal(&m.room);
        thd_join(m.reader, NULL);
    }
    if (m.ring) {
        thd_sleep(5);                       /* until the driver has stopped the channel */
        snd_mem_free(m.ring);
    }
    if (m.shown >= 0) pvr_wait_render_done();   /* the last picture may still be drawn */
    for (int i = 0; i < 2; i++)
        if (m.vram[i]) pvr_mem_free(m.vram[i]);
    free(m.slots);
    sem_destroy(&m.room);
    memset(&m, 0, sizeof(m));
}
