/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021151c4[];

void func_0203c2c8(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)data_021151c4;
    *(u16 *)((u8 *)t0 + 0x14) = 0x7fff;
    *(u32 *)((u8 *)t0 + 0x1c) = 0x1f000;
    *(u8 *)((u8 *)t0 + 0x11) = 0;
    s32 t1 = *(u32 *)data_021151c4;
    *(u32 *)((u8 *)t1 + 0x18) = p1;
    *(u16 *)((u8 *)t1 + 0x14) = 0x7fff;
    *(u32 *)((u8 *)t1 + 0x20) = 0;
    *(u8 *)((u8 *)t1 + 0x11) = 1;
    *(u8 *)((u8 *)t1 + 0x10) = 0;
    *(u8 *)((u8 *)*(u32 *)data_021151c4 + 0x12) = 1;
}

#pragma thumb reset
