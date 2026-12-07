/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a148();
s32 func_0206c4dc();

void func_0206a840(s32 p0) {
    s32 t0 = func_0206a148();
    func_0206c4dc(p0, t0);
}

#pragma thumb reset
