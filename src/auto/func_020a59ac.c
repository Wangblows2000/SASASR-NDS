/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e378c();
s32 func_020a5910();

void func_020a59ac(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020e378c(p2);
    func_020a5910(p0, p1, p2, t0);
}

#pragma thumb reset
