#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0xcc];
} UnkStruct_02049010_item;

typedef struct {
    s32 count;
    u8 used[4];
    UnkStruct_02049010_item items[2];
} UnkStruct_02049010;

extern u32 gAssetCache;
void FrontEndModel_Unload(UnkStruct_02049010_item *);
void AssetCache_Clear(u32);
void Heap_ResetTemp(void);
void FrontEndModel_dtor(void *);
void __cxa_vec_cleanup(void *, u32, u32, void (*)(void *));

static inline void removeAt(UnkStruct_02049010 *o, s32 i) {
    if (o->used[i]) {
        FrontEndModel_Unload(&o->items[i]);
        o->used[(u32)i] = 0;
        o->count--;
    }
}

UnkStruct_02049010 *FrontEndScene_dtor(UnkStruct_02049010 *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        removeAt(o, i);
        o->count = 0;
    }
    AssetCache_Clear(gAssetCache);
    Heap_ResetTemp();
    __cxa_vec_cleanup(o->items, 2, 0xcc, FrontEndModel_dtor);
    return o;
}

#pragma thumb reset
