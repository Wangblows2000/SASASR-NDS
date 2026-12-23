#ifndef ENGINE_MODEL_MODELANIM_H
#define ENGINE_MODEL_MODELANIM_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "engine/Model/AnimState.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct MapItemTransform MapItemTransform;
typedef struct ModelAnim ModelAnim;
typedef struct ModelAnimFile ModelAnimFile;
typedef struct ModelAnimJoint ModelAnimJoint;
typedef struct ModelAnimState ModelAnimState;
typedef struct NameHash NameHash;
typedef struct Obj_020030d0 Obj_020030d0;
typedef struct UnkStruct_02003250_Data UnkStruct_02003250_Data;

struct ModelAnimState {
    /* 000 */ fx32 frame;
    /* 004 */ fx32 weight;
    /* 008 */ ModelAnim *anim;
    /* 00c */ u8 interpolate;  /* 1 = blend between two frames by the fraction of frame */
};

struct MapItemTransform {
    /* 000 */ s32 scaleX;
    /* 004 */ s32 scaleY;
    /* 008 */ s32 offsetX;
    /* 00c */ s32 offsetY;
    /* 010 */ s32 angle;
};

struct ModelAnim {
    /* 000 */ void *unk_0;
    /* 004 */ NameHash key;  /* default package + name */
    /* 008 */ s32 refCount;
    /* 00c */ ModelAnimFile *data;  /* 0 while a streamed animation is not in memory */
    /* 010 */ NameHash package;
    /* 014 */ NameHash name;
    /* 018 */ u8 isStreamed;  /* 1 = created without loading, holds no resource reference */
    /* 019 */ u8 pad_19[0x3];
    /* 01c */ s32 fileSize;  /* 1 when loaded at once */
    /* 020 */ u8 *rotKeys;
    /* 024 */ s32 numRotKeys;  /* 1/256 turn */
    /* 028 */ fx32 *transKeys;
    /* 02c */ s32 numTransKeys;
    /* 030 */ fx32 *scaleKeys;
    /* 034 */ s32 numScaleKeys;
};

struct ModelAnimFile {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 numFrames;
    /* 008 */ s32 numJoints;
    /* 00c */ ModelAnimJoint joints[1];
};

struct Obj_020030d0 {
    void *vt;
    s32 f4;
    s32 f8;
    MapItemTransform *fc;
    NameHash f10;
    NameHash f14;
    u8 f18;
    s32 f1c;
    u8 *f20;
    s32 f24;
    u8 *f28;
    s32 f2c;
    u8 *f30;
    s32 f34;
};

struct UnkStruct_02003250_Data {
    u8 unk0[8];
    u32 unk8;
    u8 unkC[1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 ModelAnim_vtable[];

Obj_020030d0 *ModelAnim_Load(NameHash a, NameHash b, NameHash id, BOOL flag);
u32 ModelAnim_LoadIfPresent(NameHash a, NameHash b, NameHash c, u32 d);
ModelAnim *ModelAnim_dtor(ModelAnim *self);
ModelAnim *ModelAnim_deletingDtor(ModelAnim *self);
void ModelAnim_ReadInto(ModelAnim *self, UnkStruct_02003250_Data *d, u32 c);
void ModelAnim_ClearData(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MODEL_MODELANIM_H */
