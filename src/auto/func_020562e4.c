/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118b2c[];

s32 func_020562e4(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02118b2c + 0x8);
    if (t0 == *(u32 *)((u8 *)data_02118b2c + 0xc)) {
        return 1;
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02118b2c + 0x10) + (t0 << 2)) = p0;
    *(u32 *)((u8 *)data_02118b2c + 0x8) = (*(u32 *)((u8 *)data_02118b2c + 0x8) + 0x1);
    return 0;
}

#pragma thumb reset
