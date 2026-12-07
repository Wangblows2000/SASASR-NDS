/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021295f0[];

void func_020d3120(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)data_021295f0 + 0xc) + 0x50d) = 0;
    *(u16 *)((u8 *)*(u32 *)((u8 *)data_021295f0 + 0x10) + 0x1316) = 0;
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_021295f0 + 0xc) + 0x51c);
    if (t0 != 0) {
        ((s32 (*)())t0)(0x11, p0, t0, data_021295f0);
    }
}

#pragma thumb reset
