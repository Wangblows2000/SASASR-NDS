/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c61c();

s32 func_0204ac74(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x798);
    if ((u32)t0 < (u32)0x10) {
        *(u32 *)((u8 *)((s32)p0 + (0xc * t0)) + 0x79c) = p1;
        func_0206c61c(((s32)((u8 *)p0 + 0x7a0) + (0xc * *(u32 *)((u8 *)p0 + 0x798))), p2);
        *(u32 *)((u8 *)p0 + 0x798) = (*(u32 *)((u8 *)p0 + 0x798) + 0x1);
        return 1;
    }
    return 0;
}

#pragma thumb reset
