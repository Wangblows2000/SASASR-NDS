/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a148();
s32 func_020e834c();
s32 func_0206c500();

void func_0206a890(s32 p0) {
    func_0206a148();
    s32 t0 = func_020e834c();
    func_0206c500(p0, ~t0);
}

#pragma thumb reset
