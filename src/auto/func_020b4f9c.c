/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b56e4();

s32 func_020b4f9c(u8 *p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((s32)p1 == 0) {
        s32 t1 = func_020b56e4();
        v0 = t1;
    }
    if (v0 == 1) {
        *(u32 *)p0 = 0x2300;
    } else {
        return 0;
    }
    return 1;
}

#pragma thumb reset
