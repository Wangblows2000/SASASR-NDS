/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce66c();
s32 func_020ce688();

void func_020ce7ac(s32 p0, s32 p1, s32 p2) {
    s32 v0 = 1;
    if ((s32)p2 != 2) {
        v0 = 0;
    }
    func_020ce66c(p0, 0x2b, ((u32)(s32)p1 >> (4 - v0)), p1);
    func_020ce688(p0, 1);
}

#pragma thumb reset
