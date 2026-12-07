/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5174();
s32 func_02074d88();
s32 func_02074e58();

void func_02075400(s32 p0, s32 p1) {
    func_020d5174(p0, 0, 0xc);
    func_02074d88(p0, p1);
    func_02074e58(p0, 3);
}

#pragma thumb reset
