#ifndef ENGINE_RESOURCE_PARAMFILE_H
#define ENGINE_RESOURCE_PARAMFILE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/RenderList.h"
#include "game/Menu/ScriptParams.h"
#include "game/types.h"

typedef struct AsfxTiming AsfxTiming;
typedef struct Frustum Frustum;
typedef struct Heap Heap;
typedef struct HeapTempBlock HeapTempBlock;
typedef struct PackedQuat PackedQuat;
typedef struct ParamFile ParamFile;
typedef struct ParamFileHeader ParamFileHeader;
typedef struct ParamRow ParamRow;
typedef struct ParamTable ParamTable;
typedef struct ParamValue ParamValue;
typedef struct Plane Plane;
typedef struct ShadowResources ShadowResources;
typedef struct Texture Texture;
typedef struct VecConstants VecConstants;
typedef struct VecFx32 VecFx32;
typedef struct W9KEnt W9KEnt;
typedef struct W9KNamed W9KNamed;
typedef struct W9KRoot_ParamFile_Parse W9KRoot_ParamFile_Parse;
typedef struct W9KSet W9KSet;
typedef struct W9KTab W9KTab;

typedef enum HeapId {
    HEAP_PERMANENT = 0,
    HEAP_RACE = 1,
    HEAP_FRONT_END = 2,
    NUM_HEAPS = 3
} HeapId;

typedef enum HeapTag {
    HEAPTAG_FREE = 0,
    HEAPTAG_NEW = 1,
    HEAPTAG_NEW_ARRAY = 2,
    HEAPTAG_RAW = 3
} HeapTag;

typedef enum G3dDirty {
    G3D_DIRTY_PROJECTION = 1,
    G3D_DIRTY_LIGHT = 2
} G3dDirty;

typedef enum AsfxState {
    ASFX_ON_START = 0,
    ASFX_ON_SWAP = 1,
    ASFX_IDLE = 2,
    ASFX_ATTACK = 3,
    ASFX_ATTACK2 = 4,
    ASFX_OFF_END = 5,
    ASFX_OFF_RESTORE = 6,
    ASFX_LEFT = 7,
    ASFX_RIGHT = 8
} AsfxState;

typedef enum AsfxAnim {
    ASFXANIM_ON = 0,
    ASFXANIM_OFF = 1,
    ASFXANIM_IDLE = 2,
    ASFXANIM_ATK = 3,
    ASFXANIM_ATK2 = 4,
    ASFXANIM_LEFT = 5,
    ASFXANIM_RIGHT = 6,
    NUM_ASFX_ANIMS = 7
} AsfxAnim;

typedef enum ParamTypeKey {
    PARAM_TYPE_INT = 4226049810,
    PARAM_TYPE_UINT = 506094843,
    PARAM_TYPE_STRING = 3074791461,
    PARAM_TYPE_HASH = 3519057088
} ParamTypeKey;

struct AsfxTiming {
    /* 000 */ s32 on;
    /* 004 */ s32 off;
};

typedef u32 StringKey;

struct ParamFile {
    /* 000 */ ParamFileHeader *data;
    /* 004 */ s32 numTables;
    /* 008 */ ParamTable **tables;
    /* 00c */ StringKey fxType;
    /* 010 */ StringKey stringType;
    /* 014 */ StringKey intType;
    /* 018 */ StringKey uintType;
};

struct Frustum {
    /* 000 */ Plane planes[5];
};

struct HeapTempBlock {
    /* 000 */ s32 tag;
    /* 004 */ struct Heap *heap;
    /* 008 */ struct HeapTempBlock *prev;
    /* 00c */ u32 magic;  /* HEAP_TEMP_MAGIC */
};

struct PackedQuat {
    /* 000 */ u16 v[3];
};

struct ParamFileHeader {
    /* 000 */ u32 magic;
    /* 004 */ s32 numTables;
    /* 008 */ u32 tableOffsets[1];
};

struct ParamValue {
    /* 000 */ StringKey key;
    /* 004 */ StringKey type;
    /* 008 */ u32 value;
};

struct ParamRow {
    /* 000 */ s32 numValues;
    /* 004 */ StringKey key;
    /* 008 */ char name [32];
    /* 028 */ ParamValue values[1];
};

struct ParamTable {
    /* 000 */ StringKey key;
    /* 004 */ char name [32];
    /* 024 */ s32 numRows;
    /* 028 */ ParamRow *rows[1];  /* file offsets until ParamTable_Relocate */
};

struct ShadowResources {
    /* 000 */ Texture *texture;
    /* 004 */ u32 displayListSize;
    /* 008 */ u32 *displayList;
};

struct VecConstants {
    /* 000 */ VecFx32 one;  /* gVecOne */
    /* 00c */ VecFx32 unitZ;
    /* 018 */ VecFx32 unitY;  /* gVecUp */
    /* 024 */ VecFx32 unitX;
    /* 030 */ VecFx32 zero;  /* gVecZero */
    /* 03c */ VecFx32 half;  /* 0.5, 0.5, 0.5 */
};

struct W9KNamed {
    u32 key;
};

struct W9KTab {
    u32 count;
    u8 unk4[0x24];
    W9KEnt ents[1];     /* 0x28 */
};

struct W9KSet {
    u8 unk0[0x24];
    u32 count;          /* 0x24 */
    W9KTab *objs[1];    /* 0x28 */
};

struct W9KRoot_ParamFile_Parse {
    ParamFileHeader *base;   /* 0x00 */
    u32 count;          /* 0x04 */
    u32 *tab;           /* 0x08 */
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const char data_02107c3c[];
extern const char data_02107c40[];
extern const char data_02107c48[];
extern const char data_02107c4c[];

s32 ParamRow_GetUintByKey(ParamRow *t, u32 key, s32 def);
s32 ParamRow_GetIntByKey(ParamRow *t, u32 key, s32 def);
s32 ParamRow_GetInt(ParamRow *t, const char *name, s32 def);
s32 ParamRow_GetFixed(ParamRow *t, const char *name, s32 def);
ParamRow *ParamTable_FindRowByKey(ParamTable *s, u32 key);
ParamRow *ParamTable_FindRow(ParamTable *s, const char *name);
void ParamTable_Relocate(ParamFile *ids, u32 base, W9KSet *s);
void ParamFile_ctor(ParamFile *self);
void ParamFile_Parse(W9KRoot_ParamFile_Parse *self);
W9KNamed *ParamFile_FindTableByKey(ParamFile *self, u32 key);
W9KNamed *ParamFile_FindTable(ParamFile *self, const char *name);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RESOURCE_PARAMFILE_H */
