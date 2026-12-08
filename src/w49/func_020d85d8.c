#include <nitro/types.h>

extern u32 data_02129a7c;
extern u16 data_02129a80[];

#pragma thumb on

void func_020d85d8(void) {
    s32 i;
    data_02129a7c = 0;
    for (i = 0; i < 9; i++) {
        data_02129a80[i] = 0;
    }
}

#pragma thumb reset
