/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bf884();

s32 func_020bf89c(s32 p0, s32 p1) {
    if ((0x8000 & *(u16 *)((u8 *)p0 + ((s32)((u8 *)p1 + -0x1) << 1))) != 0) {
        return -1;
    }
    s32 t0 = func_020bf884(p0, p1);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
