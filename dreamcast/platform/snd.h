/* Interface between the sound modules (snd.c, snd_seq.c, snd_stream.c). */
#ifndef DC_SND_H
#define DC_SND_H

#include "dc_platform.h"

/* AICA channel numbers: 0-15 are the former DS channels, 16-19 the two stereo streams. */
#define SND_AICA_STREAM 16

/* Streams: slot 0 plays the music sequences, slot 1 the streamed cues (all-star themes, credits). */
enum { SND_STREAM_MUSIC, SND_STREAM_CUE, SND_NUM_STREAMS };

/* --- snd.c: AICA access, only for the sound thread ------------------------------------------- */
void snd_upload(u32 dst, const void *src, u32 bytes);  /* dst and bytes multiple of 32, src aligned */
void snd_chan_start(int ch, u32 addr, u32 type, u32 samples, bool loop, u32 freq, u32 vol, u32 pan, bool delay);
void snd_chan_start_sync(u32 mask);
void snd_chan_update(int ch, u32 freq, u32 vol, u32 pan);
void snd_chan_stop(int ch);
/* Level of everything on the AICA. The music peaks at 1.26 times full scale with the volume the game
 * uses; this keeps it in the range of the channel volume, in the original balance to the effects. */
#define SND_HEADROOM 0.75f
#define SND_FREQ_HOLD 172                 /* slowest AICA rate: keeps a paused stream's decoder state */

/* --- snd_stream.c ----------------------------------------------------------------------------- */
bool dcs_setup(void);                           /* buffers and the reader thread */
void dcs_tick(void);                            /* called by the sound thread */
void dcs_play(int slot, const char *name, u32 start_ms);  /* name without directory and suffix */
void dcs_halt(int slot);
void dcs_hold(int slot, bool on);
void dcs_volume(int slot, float left, float right);       /* 1.0: level of the original */
bool dcs_active(int slot);                      /* from play until halt or the end */
u32 dcs_pos_ms(int slot);
u32 dcs_length_ms(int slot);

/* --- hook for the game's loaders: new sample data lies at `data` ------------------------------- */
void dc_snd_sample_loaded(const void *data, u32 bytes, u32 format);

/* Directory of the .dcs files. The build may point it elsewhere before SND_Init. */
extern const char *snd_music_dir;

/* --- SDK functions, signatures as in include/libs/NitroSDK/snd and include/libs/NitroSystem/snd.
 * Those headers cannot be included together with the C library (they define bool and size_t). */
void SND_Init(void);
void SND_LockChannel(s32 mask, s32 flags);
void SND_UnlockChannel(s32 mask, s32 flags);
BOOL SND_FlushCommand(u32 flags);
void SND_SetupChannelPcm(u32 ch, u32 format, u32 data, u32 loop, u32 loopStart, u32 len, u32 volume, u32 shift,
                         u32 timer, u32 pan);
void SND_StartTimer(s32 chMask, s32 capMask, s32 alarmMask, s32 flags);
void SND_StopTimer(u32 chMask, u32 capMask, u32 alarmMask, u32 flags);
void SND_SetupAlarm(u32 no, u32 tick, u32 period, u32 func, u32 arg);
void SND_SetChannelTimer(s32 mask, s32 timer);
void SND_SetChannelVolume(s32 mask, s32 volume, s32 shift);
void SND_SetChannelPan(s32 mask, s32 pan);
s32 SND_GetChannelStatus(void);
u16 SND_CalcChannelVolume(s32 db);
extern const u8 sVolumeTable_snd_util[];  /* from the user's ROM (gen_data.py) */

void NNS_SndInit(void);
void NNS_SndMain(void);
BOOL NNS_SndArcPlayerSetup(void *heap);
void NNS_SndHandleInit(u8 *handle);
s32 NNS_SndArcLoadSeq(s32 seq, s32 heap);
s32 NNS_SndArcPlayerStartSeq(s32 handle, s32 seq);
void NNS_SndPlayerStopSeq(u8 *handle, s32 frames);
void NNS_SndPlayerStopSeqAll(u32 frames);
void NNS_SndPlayerSetVolume(void *volatile *handle, u8 volume);
void NNS_SndPlayerSetTempoRatio(void *volatile *handle, s32 ratio);
s32 NNS_SndHeapCreate(s32 memory, s32 size);
void NNS_SndHeapDestroy(u8 *heap);
BOOL NNS_SndArcInitWithResult(void *arc, const char *path, u32 heap, u32 symbols);
void NNS_SndArcInit(void *arc, const char *path, u32 heap, u32 symbols);
void NNS_SndArcStrmInit(s32 priority, s32 heap);
void NNS_SndStrmHandleInit(u8 *handle);
void NNS_SndStrmHandleRelease(u8 *handle);
s32 NNS_SndArcStrmStart(s32 handle, s32 stream, s32 offset_ms);
void NNS_SndArcStrmStop(void **handle, s32 frames);
void NNS_SndArcStrmSetChannelVolume(void **handle, s32 channel, s32 volume);
u32 NNS_SndArcStrmGetCurrentPlayingPos(u8 **handle);
u32 NNS_SndArcStrmGetTimeLength(u8 **handle);

#endif /* DC_SND_H */
