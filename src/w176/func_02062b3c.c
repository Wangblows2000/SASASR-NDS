#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c85[];

void func_02062b3c(void) {
    u32 i;
    for (i = 0; i < 2; i++) {
        data_02118c85[i] = 1;
    }
}

#pragma thumb reset
