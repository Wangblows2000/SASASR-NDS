/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e378c();
s32 func_0206c9d4();

void func_0206c9c0(s32 p0) {
    s32 t0 = func_020e378c();
    func_0206c9d4(p0, t0);
}

#pragma thumb reset
