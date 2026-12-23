#ifndef ENGINE_RESOURCE_ASSETCACHE_H
#define ENGINE_RESOURCE_ASSETCACHE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"

typedef struct Asset Asset;
typedef struct AssetCache AssetCache;
typedef struct AssetCacheEntry AssetCacheEntry;
typedef struct ModelAnim ModelAnim;
typedef struct ModelData ModelData;
typedef struct NameHash NameHash;
typedef struct UnkStruct_020050b4 UnkStruct_020050b4;
typedef struct UnkStruct_020050b4_Entry UnkStruct_020050b4_Entry;
typedef struct UnkStruct_02005138 UnkStruct_02005138;
typedef struct UnkStruct_02005138_Entry UnkStruct_02005138_Entry;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkStruct_02005254 UnkStruct_02005254;
typedef struct UnkStruct_02005254_Entry UnkStruct_02005254_Entry;
typedef struct UnkStruct_02005254_Obj UnkStruct_02005254_Obj;
typedef struct UnkStruct_02005254_Vtbl UnkStruct_02005254_Vtbl;

struct Asset {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ NameHash key;  /* 00 vtable: 0 dtor, 4 deletingDtor 08 */
    /* 008 */ s32 refCount;
};

struct AssetCache {
    /* 000 */ s32 count;
    /* 004 */ s32 capacity;
    /* 008 */ struct { NameHash key; struct Asset *asset; } *entries;  /* sorted by key */
};

struct AssetCacheEntry {
    /* 000 */ void *unk_04;
};

struct UnkStruct_020050b4_Entry {
    u32 key;
    ModelData *item;
};

struct UnkStruct_020050b4 {
    s32 count;
    u32 unk4;
    UnkStruct_020050b4_Entry *entries;
};

struct UnkStruct_02005254_Vtbl {
    void *unk0;
    void (*unk4)(UnkStruct_02005254_Obj *self);
};

struct UnkStruct_02005254_Obj {
    UnkStruct_02005254_Vtbl *vtbl;
};

struct UnkStruct_02005254_Entry {
    u32 key;
    UnkStruct_02005254_Obj *obj;
};

struct UnkStruct_02005254 {
    s32 count;
    u32 unk4;
    UnkStruct_02005254_Entry *entries;
};

struct UnkStruct_02005138_Entry {
    u32 key;
    ModelAnim *item;
};

struct UnkStruct_02005138 {
    s32 count;
    u32 unk4;
    UnkStruct_02005138_Entry *entries;
};

#ifdef __cplusplus
extern "C" {
#endif

void AssetCache_Add(UnkStruct_020050b4 *table, ModelData *item);
ModelAnim *AssetCache_Find(UnkStruct_02005138 *table, NameHash key);
s32 AssetCache_Release(UnkStruct_020051b0_AssetCache_Release *m, UnkStruct_020051b0_Obj *obj);
void AssetCache_Clear(UnkStruct_02005254 *table);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RESOURCE_ASSETCACHE_H */
