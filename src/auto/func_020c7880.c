/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c0864();
s32 func_020c799c();
s32 func_020c0884();

s32 func_020c7880(s32 p0, s32 p1) {
    if ((u32)((s32)((u8 *)p0 + 0x3) & ~3) > (u32)((s32)p0 + (s32)p1)) {
        return 0;
    }
    if ((u32)(((s32)p0 + (s32)p1) - ((s32)((u8 *)p0 + 0x3) & ~3)) < (u32)0x10) {
        return 0;
    }
    s32 t0 = func_020c0864((((s32)((u8 *)p0 + 0x3) & ~3) + 0x10), ((((s32)p0 + (s32)p1) - ((s32)((u8 *)p0 + 0x3) & ~3)) - 0x10), 0);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020c799c(((s32)((u8 *)p0 + 0x3) & ~3), t0);
    if (t1 == 0) {
        func_020c0884(t0);
        return 0;
    }
    return ((s32)((u8 *)p0 + 0x3) & ~3);
}

#pragma thumb reset
