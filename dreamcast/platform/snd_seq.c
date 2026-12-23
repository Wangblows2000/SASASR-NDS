/* Music and streamed cues behind the NNS_Snd* functions that the game uses.
 *
 * Sequence n of ssr.sdat is played from the recording seqNN.dcs, a streamed cue X.dss from x.dcs;
 * convert_audio.py makes both. Fades, volumes and the pause work as in the original player:
 * one step per NNS_SndMain call, volumes on the linear scale of the original decibel table. */
#include "snd.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    void **handle;                        /* the game tests *handle to see whether music is playing */
    bool active, stopping;
    u8 volume;                            /* 0-127 */
    s32 fade_from, fade_frame, fade_frames;
} SeqPlayer;

typedef struct {
    void **handle;                        /* also the owner of a parked cue */
    bool parked;                          /* stopped, but kept for a start at the same position */
    char name[24];
} CuePlayer;

static SeqPlayer sSeq;
static CuePlayer sCue;

/* --- sequences ------------------------------------------------------------------------------------ */

static float fade_level(void) {
    if (!sSeq.stopping) return 1.0f;
    return sSeq.fade_from * (sSeq.fade_frames - sSeq.fade_frame) / (127.0f * sSeq.fade_frames);
}

static void seq_volume(void) {
    float v = sSeq.volume / 127.0f * fade_level();
    dcs_volume(SND_STREAM_MUSIC, v, v);
}

static void seq_end(void) {
    if (!sSeq.active) return;
    dcs_halt(SND_STREAM_MUSIC);
    if (sSeq.handle && *sSeq.handle == &sSeq) *sSeq.handle = NULL;
    sSeq.handle = NULL;
    sSeq.active = false;
}

static void seq_stop(s32 frames) {
    if (!sSeq.active) return;
    if (frames <= 0) { seq_end(); return; }
    sSeq.fade_from = (s32)(127.0f * fade_level());
    sSeq.stopping = true;
    sSeq.fade_frame = 0;
    sSeq.fade_frames = frames;
}

void NNS_SndInit(void) { snd_init_dc(); }

void NNS_SndMain(void) {
    if (!sSeq.active) return;
    if (!dcs_active(SND_STREAM_MUSIC)) { seq_end(); return; }
    if (sSeq.stopping) {
        if (++sSeq.fade_frame >= sSeq.fade_frames) { seq_end(); return; }
        seq_volume();
    }
}

BOOL NNS_SndArcPlayerSetup(void *heap) { (void)heap; return TRUE; }

void NNS_SndHandleInit(u8 *handle) { *(void **)handle = NULL; }

s32 NNS_SndArcLoadSeq(s32 seq, s32 heap) { (void)seq; (void)heap; return TRUE; }

s32 NNS_SndArcPlayerStartSeq(s32 handle, s32 seq) {
    char name[24];
    seq_end();
    snprintf(name, sizeof(name), "seq%02d", (int)(seq & 0xff));
    memset(&sSeq, 0, sizeof(sSeq));
    sSeq.handle = (void **)handle;
    *sSeq.handle = &sSeq;
    sSeq.active = true;
    sSeq.volume = 127;
    seq_volume();
    dcs_play(SND_STREAM_MUSIC, name, 0);
    return TRUE;
}

void NNS_SndPlayerStopSeq(u8 *handle, s32 frames) {
    if (*(void **)handle) seq_stop(frames);
}

void NNS_SndPlayerStopSeqAll(u32 frames) { seq_stop(frames); }

void NNS_SndPlayerSetVolume(void *volatile *handle, u8 volume) {
    if (!*handle) return;
    sSeq.volume = volume & 0x7f;
    seq_volume();
}

/* The game uses two ratios: 1 (of 256) together with volume 0 as pause, and 256. */
void NNS_SndPlayerSetTempoRatio(void *volatile *handle, s32 ratio) {
    if (*handle) dcs_hold(SND_STREAM_MUSIC, ratio < 0x80);
}

static void cue_end(void) {
    dcs_halt(SND_STREAM_CUE);
    if (!sCue.parked && sCue.handle && *sCue.handle == &sCue) *sCue.handle = NULL;
    sCue.handle = NULL;
    sCue.parked = false;
}

/* --- sound heaps and archives: nothing is loaded through them any more ------------------------------ */

s32 NNS_SndHeapCreate(s32 memory, s32 size) { (void)size; return memory; }
void NNS_SndHeapDestroy(u8 *heap) { (void)heap; }

BOOL NNS_SndArcInitWithResult(void *arc, const char *path, u32 heap, u32 symbols) {
    (void)arc; (void)path; (void)heap; (void)symbols;
    return TRUE;
}

/* Used for the .dss files, each a small archive with one stream: remembers the file's name. */
void NNS_SndArcInit(void *arc, const char *path, u32 heap, u32 symbols) {
    (void)arc; (void)heap; (void)symbols;
    const char *base = strrchr(path, '/');
    u32 i;
    if (sCue.parked) cue_end();
    base = base ? base + 1 : path;
    for (i = 0; i < sizeof(sCue.name) - 1 && base[i] && base[i] != '.'; i++)
        sCue.name[i] = (char)tolower((unsigned char)base[i]);
    sCue.name[i] = 0;
}

/* --- streamed cues ------------------------------------------------------------------------------------ */

void NNS_SndArcStrmInit(s32 priority, s32 heap) { (void)priority; (void)heap; }

void NNS_SndStrmHandleInit(u8 *handle) { *(void **)handle = NULL; }

void NNS_SndStrmHandleRelease(u8 *handle) {
    if (sCue.handle == (void **)handle) cue_end();
    *(void **)handle = NULL;
}

s32 NNS_SndArcStrmStart(s32 handle, s32 stream, s32 offset_ms) {
    (void)stream;
    if (sCue.parked && sCue.handle == (void **)handle && offset_ms > 0 && dcs_active(SND_STREAM_CUE)) {
        dcs_hold(SND_STREAM_CUE, false);
    } else {
        cue_end();
        dcs_volume(SND_STREAM_CUE, 1.0f, 1.0f);
        dcs_play(SND_STREAM_CUE, sCue.name, offset_ms > 0 ? offset_ms : 0);
    }
    sCue.parked = false;
    sCue.handle = (void **)handle;
    *sCue.handle = &sCue;
    return TRUE;
}

/* The game pauses a cue by stopping it and starting it at the old position. */
void NNS_SndArcStrmStop(void **handle, s32 frames) {
    (void)frames;
    if (!*handle) return;
    dcs_hold(SND_STREAM_CUE, true);
    sCue.parked = true;
    *handle = NULL;
}

void NNS_SndArcStrmSetChannelVolume(void **handle, s32 channel, s32 volume) {
    static float level[2];
    if (!*handle) return;
    level[channel & 1] = (volume < 0 ? 0 : volume > 127 ? 127 : volume) / 127.0f;
    if (channel & 1) dcs_volume(SND_STREAM_CUE, level[0], level[1]);
}

/* 0 means "not playing" to the game, so a cue that is still loading reports 1 ms. */
u32 NNS_SndArcStrmGetCurrentPlayingPos(u8 **handle) {
    if (!*handle) return 0;
    if (!dcs_active(SND_STREAM_CUE)) { cue_end(); return 0; }
    u32 ms = dcs_pos_ms(SND_STREAM_CUE);
    return ms ? ms : 1;
}

u32 NNS_SndArcStrmGetTimeLength(u8 **handle) {
    return *handle ? dcs_length_ms(SND_STREAM_CUE) : 0;
}
