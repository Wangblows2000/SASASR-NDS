/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020dabdc();
s32 func_020da484();

void func_020da5a0(s32 p0, s32 p1) {
    func_020dabdc();
    func_020da484(0xe, 0, 0, p0, p1);
}

#pragma thumb reset
