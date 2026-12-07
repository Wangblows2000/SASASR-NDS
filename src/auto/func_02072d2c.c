/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02072cf4();
s32 func_020e378c();
s32 func_020755c8();

s32 func_02072d2c(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_02072cf4();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020e378c(t0);
    s32 t2 = func_020755c8(t0, t1, p2, p3);
    if (t2 != -1) {
        if ((u32)t2 < (u32)(s32)p3) {
            *(u8 *)((u8 *)p2 + t2) = 0;
        }
    }
    return t2;
}

#pragma thumb reset
