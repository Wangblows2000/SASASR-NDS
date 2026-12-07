/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd00[];

s32 func_020744d0(s32 p0, s32 p1, s32 p2) {
    *(u16 *)data_0211dd00 = ((u32)((s32)p1 << 0x18) >> 0x18);
    *(u32 *)((u8 *)data_0211dd00 + 0x4) = 1;
    if ((s32)p2 != 0) {
        *(u16 *)data_0211dd00 = 0xff;
    }
    return *(u16 *)data_0211dd00;
}

#pragma thumb reset
