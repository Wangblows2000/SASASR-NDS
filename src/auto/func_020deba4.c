/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de248();
s32 func_020de114();
s32 func_020de16c();

s32 func_020deba4(s32 p0) {
    s32 t0 = func_020de248();
    s32 v1 = t0;
    if (t0 == 0) {
        func_020de114(1, p0);
        s32 t2 = func_020de16c(1, 0);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
