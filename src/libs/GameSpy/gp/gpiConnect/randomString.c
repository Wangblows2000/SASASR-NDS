#include <nitro/types.h>

#pragma thumb on

extern s8 data_02110488[];
u32 rand(void);

void randomString(char *buf, s32 n) {
    s32 i = 0;
    for (; i < n; i++)
        buf[i] = data_02110488[rand() % 0x3e];
    buf[i] = 0;
}

#pragma thumb reset
