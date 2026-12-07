/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cc468();
s32 func_020d5208();

s32 func_020cc260(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_020cc468(p0, p2);
    func_020d5208(t0, p1, p3);
    return 0;
}

#pragma thumb reset
