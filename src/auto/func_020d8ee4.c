/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d88dc();

s32 func_020d8ee4(s32 p0) {
    s32 t0 = func_020d88dc(5, (0x7f00 & ((s32)p0 << 8)), 0);
    s32 v1 = 0;
    if (t0 >= 0) {
        v1 = 1;
    }
    return v1;
}

#pragma thumb reset
