#include <w12/sndset.h>

#pragma thumb on

void func_02049f9c(UnkStruct_sndset_item *);
void func_02048e84(void *);

void func_02049368(UnkStruct_sndset *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            func_02049f9c(&o->items[i]);
        }
    }
    func_02048e84((u8 *)o + 0x1a0);
}

#pragma thumb reset
