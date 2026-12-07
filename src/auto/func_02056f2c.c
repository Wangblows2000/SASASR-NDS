/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cb45c();

s32 func_02056f2c(u8 *p0, s32 p1, s32 p2, u8 *p3) {
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    if ((s32)p1 == 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        *(u8 *)((u8 *)p0 + 0x11) = 0;
        s32 t1 = func_020cb45c(t0);
        if (t1 == (s32)p2) {
            *(u32 *)((u8 *)p0 + 0x20) = (*(u32 *)((u8 *)p0 + 0x20) + (s32)p2);
            *(u32 *)p3 = p2;
            return 0;
        }
    }
    *(u32 *)p3 = 0;
    return 1;
}

#pragma thumb reset
