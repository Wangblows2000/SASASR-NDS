/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c33c8();
s32 func_020c321c();
s32 func_020c32f0();

void func_020c3590(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p1 != 0) {
        s32 t0 = func_020c33c8();
        func_020c321c(t0, p2, p3);
        return;
    }
    func_020c32f0(p0, p2, p3);
}

#pragma thumb reset
