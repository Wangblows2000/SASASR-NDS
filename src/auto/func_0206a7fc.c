/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a148();
s32 func_020e89f8();
s32 func_0206c4dc();

void func_0206a7fc(s32 p0) {
    s32 t0 = func_0206a148();
    s32 t1 = func_020e89f8(0, t0);
    func_0206c4dc(p0, t1);
}

#pragma thumb reset
