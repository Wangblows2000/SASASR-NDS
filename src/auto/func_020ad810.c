/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020aeaf4();
s32 func_020ad7a8();

s32 func_020ad810(s32 p0) {
    s32 t0 = func_020aeaf4();
    if (t0 != 0) {
        s32 t1 = func_020ad7a8(p0, 1, 4);
        return t1;
    }
    return 0;
}

#pragma thumb reset
