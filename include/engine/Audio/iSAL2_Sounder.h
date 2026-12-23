#ifndef ENGINE_AUDIO_ISAL2_SOUNDER_H
#define ENGINE_AUDIO_ISAL2_SOUNDER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkStruct_0205ba30_iSAL2_Sounder_AcquireChannel UnkStruct_0205ba30_iSAL2_Sounder_AcquireChannel;
typedef struct UnkStruct_0205bb04_iSAL2_Sounder_Play UnkStruct_0205bb04_iSAL2_Sounder_Play;
typedef struct UnkStruct_0205bddc_iSAL2_Sounder_Stop UnkStruct_0205bddc_iSAL2_Sounder_Stop;
typedef struct UnkStruct_0205bf3c UnkStruct_0205bf3c;
typedef struct UnkStruct_0205c098_iSAL2_Sounder_SetFreqOffset UnkStruct_0205c098_iSAL2_Sounder_SetFreqOffset;
typedef struct UnkStruct_0205c0f0_iSAL2_Sounder_SetPan UnkStruct_0205c0f0_iSAL2_Sounder_SetPan;
typedef struct UnkStruct_0205c198_iSAL2_Sounder_SetPosition UnkStruct_0205c198_iSAL2_Sounder_SetPosition;
typedef struct UnkStruct_0205c298_iSAL2_Sounder_SetLoop UnkStruct_0205c298_iSAL2_Sounder_SetLoop;
typedef struct UnkVal_0205c098 UnkVal_0205c098;
typedef struct UnkVal_0205c0f0 UnkVal_0205c0f0;
typedef struct UnkVec_0205c198 UnkVec_0205c198;
typedef struct iSAL1_Channel iSAL1_Channel;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;
typedef struct iSAL1_Streamer iSAL1_Streamer;
typedef struct iSAL2_Sounder iSAL2_Sounder;

struct iSAL2_Sounder {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ s32 state;  /* iSALNoiseState */
    /* 080 */ u32 timerInterval;  /* ms, default 1000; XML timer/interval */
    /* 084 */ u32 timerTime;
    /* 088 */ fx32 parameters[8];  /* e.g. engine speed; index of XFADE and INDEX groups */
    /* 0a8 */ u8 isLooping;
    /* 0a9 */ u8 isTimerEnabled;  /* XML timer/enable */
    /* 0aa */ u16 randomAttenuationMin;  /* default 10000 */
    /* 0ac */ u16 randomAttenuationMax;  /* default 0 */
    /* 0ae */ u8 pad_ae[2];
    /* 0b0 */ fx32 randomFreqMin;  /* default 0.01 */
    /* 0b4 */ fx32 randomFreqMax;  /* default 2.0 */
    /* 0b8 */ fx32 randomPanMin;  /* default -1.0 */
    /* 0bc */ fx32 randomPanMax;  /* default 1.0 */
    /* 0c0 */ fx32 randomDelayMin;  /* written, never read; not set by the constructor */
    /* 0c4 */ fx32 randomDelayMax;
    /* 0c8 */ u32 randomFlags;  /* ISAL_RANDOM_FLAG_ */
    /* 0cc */ iSAL1_Channel *channel;  /* only while playing */
    /* 0d0 */ iSAL1_Streamer *streamer;  /* only while playing */
    /* 0d4 */ s32 voiceKind;  /* iSALVoiceKind */
    /* 0d8 */ u8 isStreamerReleasePending;
    /* 0d9 */ u8 pad_d9[3];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 kRandMax;
extern u8 sSounderStatics[];
extern u8 iSAL2_Sounder_vtable[];
extern char data_0210a1d0[];
extern char data_0210a1f4[];

s32 iSAL2_Sounder_ctor(u8 *p0, s32 name, s32 manager);
s32 iSAL2_Sounder_dtor(s32 p0);
s32 iSAL2_Sounder_deletingDtor(s32 p0);
s32 iSAL2_Sounder_AcquireChannel(UnkStruct_0205ba30_iSAL2_Sounder_AcquireChannel *p);
s32 iSAL2_Sounder_AcquireStreamer(u8 *p0);
BOOL iSAL2_Sounder_Play(UnkStruct_0205bb04_iSAL2_Sounder_Play *o);
s32 iSAL2_Sounder_Stop(UnkStruct_0205bddc_iSAL2_Sounder_Stop *p);
s32 iSAL2_Sounder_Pause(s32 p0);
s32 iSAL2_Sounder_Resume(s32 p0);
s32 iSAL2_Sounder_Update(UnkStruct_0205bf3c *p, u32 dt);
s32 iSAL2_Sounder_OnTimer(u8 *p0);
s32 iSAL2_Sounder_SetVolume(s32 p0, s32 p1);
BOOL iSAL2_Sounder_SetFreqOffset(UnkStruct_0205c098_iSAL2_Sounder_SetFreqOffset *p, const UnkVal_0205c098 *h);
BOOL iSAL2_Sounder_SetPan(UnkStruct_0205c0f0_iSAL2_Sounder_SetPan *p, const UnkVal_0205c0f0 *h);
s32 iSAL2_Sounder_SetPosition(UnkStruct_0205c198_iSAL2_Sounder_SetPosition *p, const UnkVec_0205c198 *a, const UnkVec_0205c198 *b);
s32 iSAL2_Sounder_SetType(s32 p0, s32 p1);
BOOL iSAL2_Sounder_SetLoop(UnkStruct_0205c298_iSAL2_Sounder_SetLoop *p, u8 b);
s32 iSAL2_Sounder_SetRandomVolume(u8 *o, u16 a, u16 b);
s32 iSAL2_Sounder_SetRandomFreq(s32 p0, u8 *p1, u8 *p2);
s32 iSAL2_Sounder_SetRandomPan(s32 p0, u8 *p1, u8 *p2);
s32 iSAL2_Sounder_SetRandomDelay(s32 p0, u8 *p1, u8 *p2);
s32 iSAL2_Sounder_SetRandomFlags(s32 p0, s32 p1);
BOOL iSAL2_Sounder_IsPlaying(iSAL2_Sounder *p);
void __sinit_iSAL2_Sounder_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL2_SOUNDER_H */
