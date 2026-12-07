#include <nitro/types.h>

#pragma thumb on

extern u8 *data_027e0064;

s32 func_02021484(void *unused, s32 v) {
    s32 i;
    u8 *t = data_027e0064 + 0xacc;
    i = 9;
    do {
        if (v >= *(s32 *)(t + i * 4 + 0xd0)) {
            return i + 1;
        }
        i--;
    } while (i >= 0);
    return 0;
}

#pragma thumb reset
