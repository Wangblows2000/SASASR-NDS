/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cea7c();

void func_02038ff8(s32 p0, s32 p1) {
    func_020cea7c(p1, 1, 0x7fff, 0x3f, 0);
}

#pragma thumb reset
