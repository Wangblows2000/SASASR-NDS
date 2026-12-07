/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020567ac();
extern u8 data_02118b2c[];

s32 func_020562bc(s32 p0) {
    s32 t0 = func_020567ac(4, p0, 0);
    *(u32 *)((u8 *)data_02118b2c + 0x10) = t0;
    if (t0 == 0) {
        return 1;
    }
    *(u32 *)((u8 *)data_02118b2c + 0xc) = p0;
    *(u32 *)((u8 *)data_02118b2c + 0x8) = 0;
    return 0;
}

#pragma thumb reset
