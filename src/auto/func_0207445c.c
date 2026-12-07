/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02073e70();
s32 func_020e1324();

s32 func_0207445c(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_02073e70(p2, p1, 1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020e1324(p0, p2, 0x100);
    s32 v2 = 1;
    if (t1 != 0) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
