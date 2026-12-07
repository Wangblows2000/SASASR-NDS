/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf70[];
s32 func_020d5174();
s32 func_020bca80();

void func_0206f3d8(u8 *p0, s32 p1, s32 p2, s32 p3) {
    if (*(u32 *)((u8 *)data_0211bf70 + 0x4) == 0) {
        func_020d5174(p0, 0, 0x68);
        *(u16 *)((u8 *)p0 + 0xa) = 1;
        *(u16 *)((u8 *)p0 + 0x4) = 1;
        *(u16 *)((u8 *)p0 + 0x8) = p1;
        *(u16 *)((u8 *)p0 + 0x6) = 0;
        *(u8 *)((u8 *)p0 + 0x11) = 0;
        *(u32 *)((u8 *)p0 + 0x14) = 0;
        *(u8 *)((u8 *)p0 + 0x10) = 0;
        *(u32 *)((u8 *)data_0211bf70 + 0x4) = (u32)p0;
        func_020bca80(p3);
    }
}

#pragma thumb reset
