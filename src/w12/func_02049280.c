#include <w12/sndset.h>

#pragma thumb on

void func_02049a00(UnkStruct_sndset_item *, u32);

void func_02049280(UnkStruct_sndset *o, UnkStruct_Handle4 key, u32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                func_02049a00(&o->items[i], a);
                return;
            }
        }
    }
}

#pragma thumb reset
