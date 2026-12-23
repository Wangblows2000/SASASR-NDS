#ifndef ENGINE_AUDIO_ISAL2_NOISE_H
#define ENGINE_AUDIO_ISAL2_NOISE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Obj_0205b984 Obj_0205b984;
typedef struct Statics_020ec004 Statics_020ec004;
typedef struct UnkStruct_0205b7a0_iSAL2_Noise_ctor UnkStruct_0205b7a0_iSAL2_Noise_ctor;
typedef struct UnkStruct_0205b90c UnkStruct_0205b90c;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;
typedef struct iSAL2_Noise iSAL2_Noise;

struct iSAL2_Noise {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ s32 state;  /* iSALNoiseState */
    /* 080 */ u32 timerInterval;  /* ms, default 1000; XML timer/interval */
    /* 084 */ u32 timerTime;
    /* 088 */ fx32 parameters[8];  /* e.g. engine speed; index of XFADE and INDEX groups */
    /* 0a8 */ u8 isLooping;
    /* 0a9 */ u8 isTimerEnabled;  /* XML timer/enable */
};

struct Statics_020ec004 {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ec004 sAngleConstants_iSAL2_Noise;
extern u8 iSAL2_Noise_vtable[];
extern u8 data_0210a128[];

UnkStruct_0205b7a0_iSAL2_Noise_ctor *iSAL2_Noise_ctor(UnkStruct_0205b7a0_iSAL2_Noise_ctor *o, s32 p1, s32 p2);
s32 iSAL2_Noise_dtor(u8 *p0);
s32 iSAL2_Noise_deletingDtor(u8 *p0);
s32 iSAL2_Noise_dtorBase(u8 *p0);
s32 iSAL2_Noise_Play(u8 *p0);
s32 iSAL2_Noise_OnTimer(void);
s32 iSAL2_Noise_Pause(u8 *p0);
s32 iSAL2_Noise_Resume(u8 *p0);
s32 iSAL2_Noise_Stop(u8 *p0);
s32 iSAL2_Noise_Update(UnkStruct_0205b90c *p, u32 dt);
s32 iSAL2_Noise_SetTimerInterval(s32 p0, s32 p1);
s32 iSAL2_Noise_SetTimerEnabled(s32 p0, s32 p1);
s32 iSAL2_Noise_SetLoop(s32 p0, s32 p1);
s32 iSAL2_Noise_SetParameter(s32 p0, s32 p1, u8 *p2);
s32 iSAL2_Noise_IsPlaying(void);
s32 iSAL2_Noise_unk_0205b984(Obj_0205b984 *o);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL2_NOISE_H */
