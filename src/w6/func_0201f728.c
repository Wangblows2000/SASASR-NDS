#include <nitro/types.h>

#pragma thumb on

extern u8 data_020ec374[][6];

u8 func_0201f728(u32 a, u32 b) {
    if (a < 2 || a > 6) {
        return 0;
    }
    if (b >= a) {
        return 0;
    }
    return data_020ec374[(u8)(a - 2)][b];
}

#pragma thumb reset
