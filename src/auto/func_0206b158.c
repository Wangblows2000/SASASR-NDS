/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a140();
s32 func_0206a148();
s32 func_020e834c();
s32 func_0206c500();

void func_0206b158(s32 p0) {
    s32 t0 = func_0206a140();
    func_0206a148(p0);
    s32 t1 = func_020e834c();
    func_0206c500(p0, (t1 & t0));
}

#pragma thumb reset
