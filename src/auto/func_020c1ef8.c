/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1484();
s32 func_020c1e20();

void func_020c1ef8(s32 p0) {
    s32 t0 = func_020c1484();
    if (t0 != 0) {
        func_020c1e20(p0);
    }
}

#pragma thumb reset
