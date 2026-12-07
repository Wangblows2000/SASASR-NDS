/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02072cf4();
s32 func_020e378c();
s32 func_020e37a0();

s32 func_02072d60(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_02072cf4();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020e378c(t0);
    if (t1 >= (s32)p3) {
        return 0;
    }
    func_020e37a0(p2, t0);
    return 1;
}

#pragma thumb reset
