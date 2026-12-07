/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020df3dc();

void func_020dfc0c(s32 p0, s32 p1) {
    func_020df3dc(p0, p1, 0xffff, 2, 1);
}

#pragma thumb reset
