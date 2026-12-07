#include <w12/sndset.h>

#pragma thumb on

void func_0204998c(UnkStruct_sndset_item *, u32, u32);

void func_020492c0(UnkStruct_sndset *o, UnkStruct_Handle4 key, u32 a, u32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                func_0204998c(&o->items[i], a, b);
                return;
            }
        }
    }
}

#pragma thumb reset
