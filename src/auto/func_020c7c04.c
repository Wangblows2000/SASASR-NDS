/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c7804();
s32 func_020c74ec();
void func_020c7dd4();
s32 func_020c7ba0();
s32 func_020c7824();

s32 func_020c7c04(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020c7804();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 v2;
        if ((s32)p2 != 0) {
            s32 t3 = func_020c74ec();
            v2 = t3;
        } else {
            v2 = 0;
        }
        s32 t4 = func_020c7ba0(p0, (u32)func_020c7dd4, v2, p0, p1);
        if ((s32)p2 != 0) {
            if (t4 != 0) {
                func_020c7824(p0, t4);
            }
        }
        v1 = t4;
    }
    return v1;
}

#pragma thumb reset
