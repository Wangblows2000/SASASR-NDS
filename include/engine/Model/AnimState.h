#ifndef ENGINE_MODEL_ANIMSTATE_H
#define ENGINE_MODEL_ANIMSTATE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AnimTrack AnimTrack;
typedef struct Body_02003e4c Body_02003e4c;
typedef struct Model Model;
typedef struct ModelAnim ModelAnim;
typedef struct ModelAnimJoint ModelAnimJoint;
typedef struct ModelAnimState ModelAnimState;
typedef struct NameHash NameHash;
typedef struct Obj_02003e4c Obj_02003e4c;
typedef struct TexAnimEntry TexAnimEntry;
typedef struct TexAnimFile TexAnimFile;
typedef struct TexAnimState TexAnimState;
typedef struct UnkCb_02003404_ModelAnimState_BlendPose UnkCb_02003404_ModelAnimState_BlendPose;
typedef struct UnkObj_02003404_ModelAnimState_BlendPose UnkObj_02003404_ModelAnimState_BlendPose;

struct AnimTrack {
    /* 000 */ s32 count;
    /* 004 */ s32 offset;
};

struct ModelAnimJoint {
    /* 000 */ AnimTrack rot[3];
    /* 018 */ AnimTrack trans[3];
    /* 030 */ AnimTrack scale[3];
};

struct TexAnimEntry {
    /* 000 */ NameHash material;
    /* 004 */ AnimTrack rot;
    /* 00c */ AnimTrack transX;
    /* 014 */ AnimTrack transY;
    /* 01c */ AnimTrack scaleX;
    /* 024 */ AnimTrack scaleY;
};

struct TexAnimFile {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 unk_04;
    /* 008 */ s32 numEntries;
    /* 00c */ TexAnimEntry entries[1];  /* key tables follow */
};

struct Body_02003e4c {
    u8 pad0[4];
    s32 shift;
    s32 nch;
    u8 padc[0x4bc - 0xc];
    s32 out[1]; /* 18 words per node: matrix at 1, translation at 10, scale at 13 */
};

struct Obj_02003e4c {
    u8 pad0[0x20];
    Body_02003e4c *b;
    u8 pad24[0x24];
    u8 idx[1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern fx32 sTexMtx[16];

void Mtx33_FromEuler(s32 *m, u16 x, u16 y, u16 z);
void ModelAnimState_Apply(ModelAnimState *p, Model *q, s32 c, s32 d, u8 e, s32 f, s32 g);
void ModelAnimState_BlendPose(void *self, UnkObj_02003404_ModelAnimState_BlendPose *obj, ModelAnim *anim, UnkCb_02003404_ModelAnimState_BlendPose cb, fx32 w, s32 f0, s32 f1, void *cbarg, BOOL set, fx32 scl);
void ModelAnimState_SetPose(void *self, Obj_02003e4c *obj, ModelAnim *anim, BOOL skipStatic, fx32 w, s32 f0, s32 f1);
void TexAnimState_Apply(TexAnimState *obj, Model *own);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MODEL_ANIMSTATE_H */
