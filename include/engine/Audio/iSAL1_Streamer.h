#ifndef ENGINE_AUDIO_ISAL1_STREAMER_H
#define ENGINE_AUDIO_ISAL1_STREAMER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebf64 Statics_020ebf64;
typedef struct UnkObj_020598a0 UnkObj_020598a0;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;
typedef struct iSAL1_Streamer iSAL1_Streamer;

struct iSAL1_Streamer {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ s32 state;  /* 0 free, 1 acquired, 2 stopped, 3 starting, 4 playing, 8 prepared; see seg21 */
    /* 080 */ s32 unk_80;  /* cleared by Reset only */
    /* 084 */ s32 unk_84;  /* cleared by Reset only */
    /* 088 */ u8 isLooping;
    /* 089 */ u8 pad_89[0x8197];
};

struct Statics_020ebf64 {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebf64 sAngleConstants_iSAL1_Streamer;
extern u8 iSAL1_Streamer_vtable[];
extern u8 data_02109934[];

UnkObj_020598a0 *iSAL1_Streamer_ctor(UnkObj_020598a0 *o, s32 name, s32 manager);
s32 iSAL1_Streamer_dtor(s32 p0);
s32 iSAL1_Streamer_deletingDtor(s32 p0);
s32 iSAL1_Streamer_dtorBase(s32 p0);
void iSAL1_Streamer_Reset(u8 *o);
s32 iSAL1_Streamer_GetState(u8 *p0);
void iSAL1_Streamer_SetLoop(s32 p0, s32 p1);
s32 iSAL1_Streamer_Acquire(u8 *p0);
s32 iSAL1_Streamer_Release(u8 *p0);
s32 iSAL1_Streamer_Open(u8 *p0, s32 p1);
s32 iSAL1_Streamer_Close(iSAL1_Streamer *o);
s32 iSAL1_Streamer_Play(void);
s32 iSAL1_Streamer_Stop(void);
s32 iSAL1_Streamer_Pause(void);
s32 iSAL1_Streamer_Resume(void);
s32 iSAL1_Streamer_Update(s32 p0, s32 dt);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_STREAMER_H */
