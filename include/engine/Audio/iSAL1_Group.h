#ifndef ENGINE_AUDIO_ISAL1_GROUP_H
#define ENGINE_AUDIO_ISAL1_GROUP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Obj_02058e10 Obj_02058e10;
typedef struct Statics_020ebee4 Statics_020ebee4;
typedef struct iSAL1_Group iSAL1_Group;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;

struct iSAL1_Group {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ iSAL1_Group *parent;  /* next group towards the output group */
    /* 080 */ iSAL1_Group *child;  /* last group that chose this one as parent; never read here */
    /* 084 */ u16 fadeCurrent;  /* attenuation added by FadeVolume */
    /* 086 */ u16 fadeTarget;
    /* 088 */ s16 fadeStep;  /* per Update, 0 = no fade active */
};

struct Statics_020ebee4 {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebee4 sAngleConstants_iSAL1_Group;
extern u8 iSAL1_Group_vtable[];

Obj_02058e10 *iSAL1_Group_ctor(Obj_02058e10 *o, s32 a, s32 b);
s32 iSAL1_Group_dtor(s32 p0);
s32 iSAL1_Group_deletingDtor(s32 p0);
void iSAL1_Group_Reset(u8 *p0);
s32 iSAL1_Group_GetVolume(s32 p0);
s32 iSAL1_Group_FadeVolume(iSAL1_Group *o, u16 v, s32 n);
s32 iSAL1_Group_SetParent(u8 *p0, s32 p1);
s32 iSAL1_Group_GetParent(u8 *p0);
s32 iSAL1_Group_Update(iSAL1_Group *o, s32 a);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_GROUP_H */
