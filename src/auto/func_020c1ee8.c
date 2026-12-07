/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c15e8();
s32 func_020c1e20();

void func_020c1ee8(s32 p0) {
    func_020c15e8();
    func_020c1e20(p0);
}

#pragma thumb reset
