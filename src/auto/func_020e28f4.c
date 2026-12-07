/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e0b44();

s32 func_020e28f4(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020e0b44(p1, 1, p2, p0);
    s32 v1 = (s32)p0;
    if ((s32)p2 != t0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
