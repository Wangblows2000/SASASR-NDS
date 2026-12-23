#include <w12/sndset.h>

#pragma thumb on

extern u8 gHeapUseTemp;
extern u32 gAssetCache;
void FrontEndModel_Unload(UnkStruct_sndset_item *);
void AssetCache_Clear(u32);
void Heap_ResetTemp(void);

void FrontEndScene_UnloadModel(UnkStruct_sndset *o, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                gHeapUseTemp = 1;
                FrontEndModel_Unload(&o->items[i]);
                o->used[i] = 0;
                o->count--;
                gHeapUseTemp = 0;
                if (o->count == 0) {
                    AssetCache_Clear(gAssetCache);
                    Heap_ResetTemp();
                }
                return;
            }
        }
    }
}

#pragma thumb reset
