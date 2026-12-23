#ifndef ENGINE_AUDIO_ISAL1_CHANNEL_DS_H
#define ENGINE_AUDIO_ISAL1_CHANNEL_DS_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/Runtime/cplus/exception.h"

typedef struct ChannelDsConstants ChannelDsConstants;
typedef struct UnkEntry_0205a2a0 UnkEntry_0205a2a0;
typedef struct UnkObj_0205a230 UnkObj_0205a230;
typedef struct UnkObj_0205a388 UnkObj_0205a388;
typedef struct UnkStruct_0205a2a0 UnkStruct_0205a2a0;
typedef struct UnkStruct_0205a4b4 UnkStruct_0205a4b4;
typedef struct UnkStruct_0205a500 UnkStruct_0205a500;
typedef struct UnkStruct_0205a500_sub UnkStruct_0205a500_sub;
typedef struct iSAL1_Channel iSAL1_Channel;
typedef struct iSAL1_Channel_DS iSAL1_Channel_DS;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;

struct iSAL1_Channel_DS {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ s32 state;  /* added slots: 58 void Reset(), 5c s32 SetLoop(u8), 60 s32 unk() returns +88, 64 s32 Acquire(), 68 s32 Release(), 6c s32 AttachData(iSAL1_ChannelData *), 70 s32 DetachData(), 74 s32 unk() returns 1, 78 s32 unk() clears +88, 7c s32 IsPlaying(), 80 s32 IsPaused() iSALChannelState */
    /* 080 */ s32 transition;  /* iSALChannelTransition */
    /* 084 */ u8 isLooping;
    /* 085 */ u8 pad_85[3];
    /* 088 */ s32 unk_88;  /* cleared at every update, returned by slot 60 */
    /* 08c */ u8 pad_8c[0x8];
    /* 094 */ s8 hwChannel;  /* DS sound channel; 8..15 are locked for this layer */
    /* 095 */ u8 pad_95;
    /* 096 */ s16 hwPan;  /* 0..127, 64 = centre: (pan + 1.0) >> 6 */
    /* 098 */ s16 hwVolume;  /* low byte volume 0..127, high byte divider shift */
    /* 09a */ u8 pad_9a[2];
    /* 09c */ u32 hwTimer;  /* 0xffb0ff / (rate * ratio), clamped to 0x10..0xffff */
};

struct UnkEntry_0205a2a0 {
    u8 pad0[0x30];
    fx32 f30;
};

struct UnkStruct_0205a2a0 {
    u8 pad0[0x34];
    UnkEntry_0205a2a0 *f34;
    u8 pad38[0x5c];
    s8 f94;
    u8 pad95[7];
    u32 f9c;
};

struct UnkStruct_0205a500_sub {
    u8 pad0[0x54];
    u16 f54;
};

struct UnkStruct_0205a500 {
    u8 pad0[0x34];
    UnkStruct_0205a500_sub *f34;
    s8 f38;
    u8 pad39[0x60 - 0x39];
    u32 f60;
    u8 pad64[0x6c - 0x64];
    u16 f6c;
    u16 f6e;
    u8 pad70[0x94 - 0x70];
    s8 f94;
    u8 pad95;
    s16 f96;
    s16 f98;
};

#ifdef __cplusplus
extern "C" {
#endif

extern ChannelDsConstants sChannelDsConstants;
extern u8 iSAL1_Channel_DS_vtable[];
extern u8 data_02109d10[];

UnkObj_0205a230 *iSAL1_Channel_DS_ctor(UnkObj_0205a230 *o, s32 a, s32 b, s8 ch);
s32 iSAL1_Channel_DS_dtor(s32 p0);
s32 iSAL1_Channel_DS_deletingDtor(s32 p0);
void iSAL1_Channel_DS_Reset(s32 p0);
s32 iSAL1_Channel_DS_ApplyVolume(s32 p0);
s32 iSAL1_Channel_DS_ApplyFreq(UnkStruct_0205a2a0 *o);
s32 iSAL1_Channel_DS_ApplyPosition(s32 p0);
s32 iSAL1_Channel_DS_ApplyPan(s32 p0);
s32 iSAL1_Channel_DS_unk_0205a32c(s32 p0);
s32 iSAL1_Channel_DS_IsPlaying(u8 *p0);
s32 iSAL1_Channel_DS_AttachData(u8 *p0, u8 *p1);
s32 iSAL1_Channel_DS_DetachData(u8 *p0);
s32 iSAL1_Channel_DS_Play(UnkObj_0205a388 *o);
BOOL iSAL1_Channel_DS_Stop(iSAL1_Channel_DS *p);
BOOL iSAL1_Channel_DS_Pause(iSAL1_Channel *p);
s32 iSAL1_Channel_DS_Resume(s32 p0);
s32 iSAL1_Channel_DS_Update(UnkStruct_0205a4b4 *p);
s32 iSAL1_Channel_DS_PS2CalcAndSetVolume(UnkStruct_0205a500 *p);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_CHANNEL_DS_H */
