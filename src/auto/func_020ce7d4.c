/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce66c();
s32 func_020ce688();

void func_020ce7d4(s32 p0, s32 p1) {
    func_020ce66c(p0, 0x40, p1);
    func_020ce688(p0, 1);
}

#pragma thumb reset
