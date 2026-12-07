/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c03ec(u8 *p0, u8 *p1) {
    u32 t0 = *(u32 *)((u8 *)p1 + 0x8);
    u32 t1 = *(u32 *)((u8 *)p1 + 0xc);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0xc) = t1;
    } else {
        *(u32 *)p0 = t1;
    }
    if (t1 != 0) {
        *(u32 *)((u8 *)t1 + 0x8) = t0;
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = t0;
    }
    return t0;
}

#pragma thumb reset
