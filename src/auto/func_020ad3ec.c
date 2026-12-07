/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad2f8();
s32 func_020ad3c8();
s32 func_020ad358();
s32 func_020ad39c();

s32 func_020ad3ec(s32 p0, s32 p1) {
    s32 t0 = func_020ad2f8();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020ad3c8(p0, p1);
    if (t1 == 0) {
        return 0;
    }
    s32 t2 = func_020ad358(p0, p1);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = func_020ad39c(p0, p1);
    if (t3 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
