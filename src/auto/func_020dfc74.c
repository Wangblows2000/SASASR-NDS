/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de248();
s32 func_020d7510();
s32 func_020de114();
s32 func_020de16c();

s32 func_020dfc74(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_020de248();
    s32 v1 = t0;
    if (t0 == 0) {
        if ((u32)(s32)p1 > (u32)3) {
            return 6;
        }
        if ((s32)p1 != 0) {
            if ((s32)p3 == 0) {
                return 6;
            }
            func_020d7510(p3, 0x50);
        }
        func_020de114(0x27, p0);
        s32 t2 = func_020de16c(0x27, 3, p1, p3, p2);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
