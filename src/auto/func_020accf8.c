/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c67c();

s32 func_020accf8(u8 *p0, s32 p1) {
    s32 t0 = func_0209c67c(p1);
    *(u32 *)p0 = t0;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    return 1;
}

#pragma thumb reset
