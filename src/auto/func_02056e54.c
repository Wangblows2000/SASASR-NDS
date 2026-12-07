/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021092ec[];
s32 func_020567ac();

s32 func_02056e54(u8 *p0) {
    *(u32 *)p0 = (u32)data_021092ec;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x11) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
    s32 t0 = func_020567ac(4, 1, 0);
    *(u32 *)((u8 *)p0 + 0x1c) = t0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    if (t0 != 0) {
        *(u32 *)t0 = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
