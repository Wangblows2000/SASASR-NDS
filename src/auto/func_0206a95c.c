/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a148();
s32 func_020e8c7c();
s32 func_0206c4dc();

void func_0206a95c(s32 p0) {
    s32 t0 = func_0206a148();
    s32 t1 = func_0206a148(p0);
    s32 t2 = func_020e8c7c(t1, t0);
    func_0206c4dc(p0, t2);
}

#pragma thumb reset
