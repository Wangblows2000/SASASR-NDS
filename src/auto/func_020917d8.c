/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209195c();
s32 func_02091c64();

s32 func_020917d8(s32 p0) {
    s32 t0 = func_0209195c();
    if (t0 != 0) {
        s32 t1 = func_02091c64(p0);
        return t1;
    }
    return -3;
}

#pragma thumb reset
