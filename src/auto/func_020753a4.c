/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5174();
s32 func_02074d80();
s32 func_02074e58();

void func_020753a4(s32 p0, s32 p1, s32 p2) {
    func_020d5174(p0, 0, 0xc);
    func_02074d80(p0, p1, p2);
    func_02074e58(p0, 2);
}

#pragma thumb reset
