#include <nitro/types.h>

#pragma thumb on

s32 SaveData_GetPercentUnlocked(u8 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 0x14; i++) {
        if ((u8)((o[0x44 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            n++;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if ((u8)((o[0x47 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            n++;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if ((u8)((o[0x4a + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            n++;
        }
    }
    return (n - 0x18) * 100 / 0x2c;
}

#pragma thumb reset
