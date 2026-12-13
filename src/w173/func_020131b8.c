#include <nitro/types.h>

#pragma thumb on

s32 func_020131b8(u8 *o)
{
    s32 sum = 0;
    s32 i;
    for (i = 0; i < 0x37; i++) {
        sum += o[i + 6] >> 3;
    }
    return sum;
}

#pragma thumb reset
