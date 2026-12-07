/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020be1c4();

s32 func_020be794(s32 p0) {
    s32 t0 = func_020be1c4();
    if (t0 != 7) {
        return 1;
    }
    s32 t1 = func_020be1c4(p0);
    if (t1 != 6) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
