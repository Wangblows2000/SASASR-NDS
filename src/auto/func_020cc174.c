/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cc174(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)((u8 *)p1 + 0xc);
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = (t0 & ~0x30);
    return 0;
}

#pragma thumb reset
