/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e378c();
s32 func_0209c67c();
s32 func_020e37a0();

s32 func_0209c140(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = func_020e378c(p0);
    s32 t1 = func_0209c67c((t0 + 0x1));
    if (t1 != 0) {
        func_020e37a0(t1, p0);
    }
    return t1;
}

#pragma thumb reset
