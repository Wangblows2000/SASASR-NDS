/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074d10();

void func_02074e48(s32 p0, s32 p1) {
    func_02074d10(p0, p1, 0xb, 0x1fffff);
}

#pragma thumb reset
