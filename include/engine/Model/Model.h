#ifndef ENGINE_MODEL_MODEL_H
#define ENGINE_MODEL_MODEL_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AnimPlayer AnimPlayer;
typedef struct Info_020395e0 Info_020395e0;
typedef struct Key_020395e0 Key_020395e0;
typedef struct Model Model;
typedef struct ModelAnimState ModelAnimState;
typedef struct ModelData ModelData;
typedef struct ModelLod ModelLod;
typedef struct Model_020395e0 Model_020395e0;
typedef union MtxFx33 MtxFx33;
typedef struct Obj_020395e0 Obj_020395e0;
typedef struct TexAnimState TexAnimState;
typedef struct UnkEntry_020397e8 UnkEntry_020397e8;
typedef struct UnkModel_020397e8 UnkModel_020397e8;
typedef struct UnkStruct_01ffedd4 UnkStruct_01ffedd4;
typedef struct UnkStruct_020394b4 UnkStruct_020394b4;
typedef struct UnkStruct_020397e8 UnkStruct_020397e8;
typedef struct UnkStruct_02039958 UnkStruct_02039958;
typedef struct VecFx32 VecFx32;

struct Model {
    /* 000 */ const void *vtable;
    /* 004 */ u8 unk_4;
    /* 005 */ u8 pad_5[0x9];
    /* 00e */ u8 unk_e;
    /* 00f */ u8 pad_f[0x1];
    /* 010 */ struct AnimPlayer *animPlayer;  /* size b4, seg00 */
    /* 014 */ ModelLod *lods;
    /* 018 */ s32 currentLod;
    /* 01c */ s32 numLods;
    /* 020 */ VecFx32 *position;  /* pointers into the owner; defaults gVecZero, kMtx33Identity, gVecOne */
    /* 024 */ MtxFx33 *rotation;
    /* 028 */ VecFx32 *scale;
    /* 02c */ u8 pad_2c[0x1];
    /* 02d */ u8 setAmbient;  /* write the ambient colour in Model_Draw */
    /* 02e */ u8 autoLod;  /* choose the level by depth */
    /* 02f */ u8 hasBounds;  /* 0 = never culled */
    /* 030 */ fx32 radius;
    /* 034 */ VecFx32 centre;  /* model space */
    /* 040 */ u8 boundsUseRotation;
    /* 041 */ u8 boundsUseScale;
    /* 042 */ u8 pad_42[0x2];
    /* 044 */ fx32 drawRange;  /* factor of 4000.0 in the >> 3 scale of G3dState, so 1.0 = 32000.0 world units = far clip */
    /* 048 */ fx32 lastDepth;
    /* 04c */ u16 ambient;  /* RGB555 */
    /* 04e */ u16 lightColour;  /* LIGHT_OWN */
    /* 050 */ VecFx32 lightDirection;  /* LIGHT_OWN */
    /* 05c */ BOOL (*preDraw)(void *arg);
    /* 060 */ void *preDrawArg;  /* FALSE = do not draw */
    /* 064 */ void (*postDraw)(void *arg);
    /* 068 */ void *postDrawArg;
    /* 06c */ ModelAnimState *anims[2];
    /* 074 */ s32 numAnims;
    /* 078 */ TexAnimState *texAnim;
    /* 07c */ s32 unk_7c;  /* passed to ModelAnimState_Apply */
    /* 080 */ s32 unk_80;
    /* 084 */ s32 polygonId;  /* 1 = keep the ids of the display list */
};

struct ModelLod {
    /* 000 */ ModelData *data;
    /* 004 */ fx32 minDistance;
};

struct Info_020395e0 {
    u8 pad0[4];
    u32 shift;
};

struct Model_020395e0 {
    u8 pad0[0xc];
    u8 fc;
    u8 padd[0x20 - 0xd];
    Info_020395e0 *f20;
};

struct Key_020395e0 {
    Model_020395e0 *m;
    s32 t;
};

struct Obj_020395e0 {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x14 - 0xf];
    Key_020395e0 *f14;
    s32 f18;
    s32 f1c;
    VecFx32 *f20;
    void *f24;
    VecFx32 *f28;
    u8 pad2c;
    u8 f2d;
    u8 f2e;
    u8 pad2f[0x44 - 0x2f];
    s32 f44;
    s32 f48;
    u16 f4c;
    u16 f4e;
    s32 f50;
    s32 f54;
    s32 f58;
    BOOL (*f5c)(void *);
    void *f60;
    void (*f64)(void *);
    void *f68;
    ModelAnimState *f6c[2];
    s32 f74;
    void *f78;
    void *f7c;
    void *f80;
    s32 f84;
};

struct UnkModel_020397e8 {
    u8 pad0[0x20];
    u8 *f20;
};

struct UnkEntry_020397e8 {
    UnkModel_020397e8 *m;
    u32 f4;
};

struct UnkStruct_020397e8 {
    u8 pad0[0x14];
    UnkEntry_020397e8 *f14;
    s32 f18;
    u8 pad1c[4];
    VecFx32 *f20;
    void *f24;
    VecFx32 *f28;
};

struct UnkStruct_02039958 {
    u8 pad0[0x14];
    void **f14;
};

struct UnkStruct_01ffedd4 {
    u8 pad0[0x20];
    VecFx32 *trans;   /* 0x20 */
    fx32 *rot;                /* 0x24 */
    fx32 *scale;              /* 0x28 */
    u8 pad2c[3];
    u8 enabled;               /* 0x2f */
    fx32 radius;              /* 0x30 */
    VecFx32 pos;      /* 0x34 */
    u8 useRot;                /* 0x40 */
    u8 useScale;              /* 0x41 */
    u8 pad42[2];
    u32 f44;                  /* 0x44 */
};

struct UnkStruct_020394b4 {
    void *vtbl;
    u8 unk4;
    u8 pad5[3];
    s32 unk8;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    u32 unk10;
    ModelLod *ents;
    u32 unk18;
    s32 count;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    s32 unk30;
    VecFx32 unk34;
    u8 unk40;
    u8 unk41;
    u8 pad42[2];
    s32 unk44;
    u8 pad48[4];
    u16 unk4C;
    u16 unk4E;
    VecFx32 unk50;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[8];
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 Model_vtable[];
extern u8 data_027e0124[];

BOOL Model_GetBounds(UnkStruct_01ffedd4 *o, VecFx32 *out, fx32 *outRadius, u32 *outF44);
void *Model_Create(void *res, ...);
void *Model_CreateWithLods(s32 p0, s32 p1);
UnkStruct_020394b4 *Model_ctor(UnkStruct_020394b4 *self, ModelData **res, s32 n);
void Model_CreateAnimPlayer(u8 *p0);
void Model_UpdateAnims(Model *self);
void Model_Draw(Obj_020395e0 *o, s32 unused, s32 t);
void Model_DrawAsync(UnkStruct_020397e8 *o);
void Model_OnDrawAsyncDone(void);
Model *Model_dtor(Model *self);
Model *Model_deletingDtor(Model *self);
void Model_GetBoundingBox(UnkStruct_02039958 *o, VecFx32 *pos, VecFx32 *size);
void Model_AttachAnim(u8 *p0, s32 p1);
void Model_DetachAnim(Model *self, void *item);
s32 Model_unk_02039a34(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MODEL_MODEL_H */
