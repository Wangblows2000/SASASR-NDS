#ifndef ENGINE_AUDIO_ISAL1_CHANNEL_H
#define ENGINE_AUDIO_ISAL1_CHANNEL_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebe9c Statics_020ebe9c;
typedef struct UnkObj_0205895c UnkObj_0205895c;
typedef struct UnkObj_02058b10 UnkObj_02058b10;
typedef struct iSAL1_Channel iSAL1_Channel;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;

struct iSAL1_Channel {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ s32 state;  /* added slots: 58 void Reset(), 5c s32 SetLoop(u8), 60 s32 unk() returns +88, 64 s32 Acquire(), 68 s32 Release(), 6c s32 AttachData(iSAL1_ChannelData *), 70 s32 DetachData(), 74 s32 unk() returns 1, 78 s32 unk() clears +88, 7c s32 IsPlaying(), 80 s32 IsPaused() iSALChannelState */
    /* 080 */ s32 transition;  /* iSALChannelTransition */
    /* 084 */ u8 isLooping;
    /* 085 */ u8 pad_85[3];
    /* 088 */ s32 unk_88;  /* cleared at every update, returned by slot 60 */
    /* 08c */ u8 pad_8c[0x8];
    /* 094 */ s8 unk_94;
    /* 095 */ u8 pad_95[0xb];
};

struct Statics_020ebe9c {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebe9c sAngleConstants_iSAL1_Channel;
extern u8 iSAL1_Channel_vtable[];
extern u8 data_0210960c[];

UnkObj_0205895c *iSAL1_Channel_ctor(UnkObj_0205895c *o, s32 name, s32 manager);
s32 iSAL1_Channel_dtor(s32 p0);
s32 iSAL1_Channel_deletingDtor(s32 p0);
s32 iSAL1_Channel_dtorBase(s32 p0);
void iSAL1_Channel_Reset(u8 *p0);
s32 iSAL1_Channel_SetLoop(iSAL1_Channel *o, u8 v);
s32 iSAL1_Channel_unk_020589f4(s32 p0);
s32 iSAL1_Channel_IsPlaying(void);
s32 iSAL1_Channel_IsPaused(void);
s32 iSAL1_Channel_AttachData(u8 *p0, u8 *p1);
s32 iSAL1_Channel_DetachData(u8 *p0);
s32 iSAL1_Channel_GetState(u8 *p0);
s32 iSAL1_Channel_GetPlaybackType(s32 p0);
s32 iSAL1_Channel_unk_02058a60(s32 p0);
s32 iSAL1_Channel_Acquire(u8 *p0);
s32 iSAL1_Channel_Release(u8 *p0);
s32 iSAL1_Channel_Play(u8 *p0);
s32 iSAL1_Channel_Stop(u8 *p0);
s32 iSAL1_Channel_Pause(iSAL1_Channel *o);
s32 iSAL1_Channel_Resume(u8 *p0);
s32 iSAL1_Channel_Update(UnkObj_02058b10 *o);
s32 iSAL1_Channel_ApplyVolume(iSAL1_Channel *o);
s32 iSAL1_Channel_ApplyFreq(iSAL1_Channel *o);
s32 iSAL1_Channel_ApplyPosition(iSAL1_Channel *o);
s32 iSAL1_Channel_ApplyPan(iSAL1_Channel *o);
s32 iSAL1_Channel_unk_02058d0c(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_CHANNEL_H */
