/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c0350();
s32 func_020c02b4();

void func_020c03c0(s32 p0) {
    s32 t0 = func_020c0350();
    func_020c02b4(t0, p0);
}

#pragma thumb reset
