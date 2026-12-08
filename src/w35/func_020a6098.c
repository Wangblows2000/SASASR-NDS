#include <nitro/types.h>

#pragma thumb on

extern s8 data_02110488[];
u32 func_020e2b34(void);

void func_020a6098(char *buf, s32 n) {
    s32 i = 0;
    for (; i < n; i++)
        buf[i] = data_02110488[func_020e2b34() % 0x3e];
    buf[i] = 0;
}

#pragma thumb reset
