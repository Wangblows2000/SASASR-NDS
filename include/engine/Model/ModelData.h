#ifndef ENGINE_MODEL_MODELDATA_H
#define ENGINE_MODEL_MODELDATA_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/EntityManager.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct ModelData ModelData;
typedef struct ModelGeometry ModelGeometry;
typedef struct ModelMaterial ModelMaterial;
typedef struct NameHash NameHash;
typedef struct Obj_02038944 Obj_02038944;
typedef struct SNDSharedWork SNDSharedWork;
typedef struct TextureRemapEntry TextureRemapEntry;
typedef struct TextureSlot TextureSlot;
typedef struct UnkStruct_02038684 UnkStruct_02038684;
typedef struct UnkStruct_02038684_Ent UnkStruct_02038684_Ent;
typedef struct UnkStruct_02038684_Sub UnkStruct_02038684_Sub;
typedef struct UnkStruct_Handle4 UnkStruct_Handle4;
typedef struct VecFx32 VecFx32;
typedef struct W9Blob40 W9Blob40;

#define SND_PLAYER_NUM             16

struct ModelData {
    /* 000 */ void *unk_0;
    /* 004 */ u32 unk_4;
    /* 008 */ u32 unk_8;
    /* 00c */ u8 isDirty;  /* display list was changed by the CPU: ModelData_Draw flushes the data cache and clears it */
    /* 00d */ u8 billboardIgnoresParent;  /* billboard matrices are multiplied by the inverse of the model rotation */
    /* 00e */ u8 pad_e[0x2];
    /* 010 */ NameHash lastAnimKey;  /* animation state that is already in the display list */
    /* 014 */ s32 lastAnimFrame;
    /* 018 */ NameHash lastTexAnimKey;
    /* 01c */ s32 lastTexAnimFrame;
    /* 020 */ ModelGeometry *geometry;
    /* 024 */ NameHash package;
    /* 028 */ NameHash name;
    /* 02c */ fx32 radius;
    /* 030 */ VecFx32 centre;
    /* 03c */ u16 ambient;  /* last value of ModelData_SetAmbient, ffff = none */
    /* 03e */ u8 pad_3e[0x2];
    /* 040 */ TextureSlot *texSlots;
    /* 044 */ s32 numTexSlots;
    /* 048 */ u8 jointChannels[32];  /* starts as 0, 1, 2 ...: animation channel of each node */
};

struct ModelMaterial {
    /* 000 */ NameHash name;
    /* 004 */ s32 diffAmbOffset;  /* position of the DIF_AMB parameter in the display list, -1 = none */
    /* 008 */ s32 texMtxOffset;  /* position of the texture matrix, -1 = none */
    /* 00c */ u16 texWidth;
    /* 00e */ u16 texHeight;
};

struct ModelGeometry {
    /* 000 */ u32 unk_000;
    /* 004 */ s32 posShift;  /* vertices are stored >> posShift; Model_Draw shifts the scale left by it */
    /* 008 */ s32 numNodes;
    /* 00c */ s32 boundsShift;
    /* 010 */ s16 minX;
    /* 012 */ s16 minY;
    /* 014 */ s16 minZ;
    /* 016 */ s16 width;
    /* 018 */ s16 height;
    /* 01a */ s16 depth;
    /* 01c */ VecFx32 centre;
    /* 028 */ fx32 radius;
    /* 02c */ ModelMaterial materials[64];
    /* 42c */ u32 numMaterials;
    /* 430 */ u32 billboardMask;  /* one bit per node: turned completely to the camera */
    /* 434 */ u32 billboardUprightMask;  /* turned around the world y axis only */
    /* 438 */ NameHash nodeNames[32];
    /* 4b8 */ u32 displayListSize;
    /* 4bc */ u32 displayList[1];  /* starts with one record of 12h words per node: command, rotation 3x3 (word 1), translation (word 10), scale (word 13); then the packed commands */
};

struct SNDSharedWork {
    /* 000 */ volatile u32 finishCommandTag;
    /* 004 */ volatile u32 playerStatus;  /* bit per active player */
    /* 008 */ volatile u16 channelStatus;  /* bit per active channel */
    /* 00a */ volatile u16 captureStatus;  /* only cleared here */
    /* 00c */ u8 pad_c[0x14];
    /* 020 */ struct { s16 variable[16]; u32 tickCounter; } player[SND_PLAYER_NUM];
    /* 260 */ s16 globalVariable[16];  /* start at -1 */
};

struct TextureRemapEntry {
    /* 000 */ char texName [16];
    /* 010 */ s32 texCommandOffset;  /* position of the command byte 2a (TEXIMAGE_PARAM) in the display list */
    /* 014 */ s32 texParamOffset;  /* position of its parameter word */
    /* 018 */ char plttName [16];
    /* 028 */ s32 plttCommandOffset;  /* command byte 2b (PLTT_BASE) */
    /* 02c */ s32 plttParamOffset;
};

struct TextureSlot {
    /* 000 */ NameHash name;  /* 1 = empty (TextureSlot_ctor) */
    /* 004 */ u32 texParam;  /* (size >> 4) << 16 | low half of TEXIMAGE_PARAM */
    /* 008 */ u32 plttParam;  /* (palette size >> 3) << 16 | palette address >> 3 */
};

struct Obj_02038944 {
    u8 pad0[0x20];
    u8 *f20;
    u8 pad24[0x40 - 0x24];
    TextureSlot *f40;
    s32 f44;
};

typedef UnkStruct_Handle4 Hash_02038420;

struct UnkStruct_02038684_Ent {
    s32 off;
    u8 unk4[0xc];
};

struct UnkStruct_02038684_Sub {
    u8 unk0[0x30];
    UnkStruct_02038684_Ent ents[0x3f];
    u8 unk420[0xc];
    u32 count;          /* 0x42c */
    u8 unk430[0x8c];
    u8 data[1];         /* 0x4bc */
};

struct UnkStruct_02038684 {
    u8 unk0[0xc];
    u8 unkC;
    u8 unkD[0x13];
    UnkStruct_02038684_Sub *sub;  /* 0x20 */
    u8 unk24[0x18];
    u16 unk3c;
};

struct W9Blob40 {
    u32 w[16];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kGxCommandParamCount[];
extern u8 ModelData_vtable[];
extern char data_02107bac[];
extern char data_02107bb8[];

ModelData *ModelData_Load(NameHash a, u32 b, u32 c, NameHash d, u8 e, u8 f);
ModelData *ModelData_LoadEx(Hash_02038420 a, const char *name, void **c, BOOL hasC, Hash_02038420 d, u8 e, u8 f);
ModelData *ModelData_dtor(ModelData *self);
ModelData *ModelData_deletingDtor(ModelData *self);
void ModelData_SetAmbient(UnkStruct_02038684 *self, u16 v);
void ModelData_SetTextureMatrix(ModelData *self, s32 i, W9Blob40 *src);
s32 ModelData_FindMaterial(ModelData *self, NameHash key);
s32 ModelData_FindNextMaterial(ModelData *self, u32 start, NameHash key);
s32 ModelData_FindNode(ModelData *self, UnkStruct_Handle4 key);
void ModelData_Draw(ModelData *p);
void ModelData_GetPackedBounds(ModelData *self, u32 *a, s16 *b, s16 *c, s16 *d, s16 *e, s16 *f, s16 *g);
void ModelData_BindTextures(Obj_02038944 *o, TextureRemapEntry *ents, u32 size, u8 alloc, s32 count, u32 *handles);
void TextureSlot_ctor(u8 *p0);
void ModelData_SetPolygonId(ModelData *self, u32 id);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MODEL_MODELDATA_H */
