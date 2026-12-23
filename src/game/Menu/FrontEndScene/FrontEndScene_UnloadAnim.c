#include <w12/sndset.h>

#pragma thumb on

extern u8 gHeapUseTemp;
void FrontEndModel_UnloadAnim(UnkStruct_sndset_item *, u32);

void FrontEndScene_UnloadAnim(UnkStruct_sndset *o, UnkStruct_Handle4 key, u32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                gHeapUseTemp = 1;
                FrontEndModel_UnloadAnim(&o->items[i], a);
                gHeapUseTemp = 0;
                return;
            }
        }
    }
}

#pragma thumb reset
