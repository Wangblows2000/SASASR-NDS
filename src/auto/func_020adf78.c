/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad804();
s32 func_020ad77c();
s32 func_020ad82c();

s32 func_020adf78(s32 p0, s32 p1, s32 p2) {
    if ((s32)p2 != 2) {
        s32 t0 = func_020ad804();
        if (t0 != 0) {
            return 1;
        }
        return 0;
    }
    s32 t1 = func_020ad77c(p1, 0);
    s32 t2 = func_020ad82c(p0, t1);
    s32 v3 = 0;
    if (t2 != 0) {
        v3 = 1;
    }
    return v3;
}

#pragma thumb reset
