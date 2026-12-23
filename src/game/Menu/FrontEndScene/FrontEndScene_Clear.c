#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0xcc];
} UnkStruct_02049068_item;

typedef struct {
    s32 count;
    u8 used[4];
    UnkStruct_02049068_item items[2];
} UnkStruct_02049068;

extern u32 gAssetCache;
void FrontEndModel_Unload(UnkStruct_02049068_item *);
void AssetCache_Clear(u32);
void Heap_ResetTemp(void);

void FrontEndScene_Clear(UnkStruct_02049068 *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            FrontEndModel_Unload(&o->items[i]);
            o->used[i] = 0;
            o->count--;
        }
        o->count = 0;
    }
    AssetCache_Clear(gAssetCache);
    Heap_ResetTemp();
}

#pragma thumb reset
