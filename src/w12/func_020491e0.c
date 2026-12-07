#include <w12/sndset.h>

#pragma thumb on

extern u8 data_02114f5d;
void func_020498ac(UnkStruct_sndset_item *, u32);

void func_020491e0(UnkStruct_sndset *o, UnkStruct_Handle4 key, u32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                data_02114f5d = 1;
                func_020498ac(&o->items[i], a);
                data_02114f5d = 0;
                return;
            }
        }
    }
}

#pragma thumb reset
