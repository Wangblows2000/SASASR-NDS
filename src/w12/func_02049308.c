#include <w12/sndset.h>

#pragma thumb on

void func_02049a60(UnkStruct_sndset_item *);

void func_02049308(UnkStruct_sndset *o, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                func_02049a60(&o->items[i]);
                return;
            }
        }
    }
}

#pragma thumb reset
