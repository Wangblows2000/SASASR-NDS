// data: 0x021040d4-0x021040f0
#include <nitro/types.h>

u32 data_021040d4[7] = { 0, 250000, 500000, 1000000, 2000000, 3000000, 4000000 };

#pragma thumb on

u32 func_02013048(s32 i)
{
    if (i >= 7) {
        return data_021040d4[6];
    }
    if (i < 0) {
        return data_021040d4[0];
    }
    return data_021040d4[i];
}

#pragma thumb reset
