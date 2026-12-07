/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c156c();
s32 func_020c1e20();

void func_020c1f0c(s32 p0) {
    s32 t0 = func_020c156c();
    if (t0 != 0) {
        func_020c1e20(p0);
    }
}

#pragma thumb reset
