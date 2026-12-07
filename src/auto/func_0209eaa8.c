/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c68c();

s32 func_0209eaa8(u8 *p0, s32 p1) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if ((s32)p1 <= 0) {
        return 0;
    }
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x8) + (s32)p1);
    s32 t1 = func_0209c68c(*(u32 *)((u8 *)p0 + 0x4), (*(u32 *)((u8 *)p0 + 0x8) + (s32)p1));
    if (t1 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x4) = t1;
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    return 1;
}

#pragma thumb reset
