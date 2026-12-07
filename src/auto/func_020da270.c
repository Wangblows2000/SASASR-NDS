/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6e0[];

void func_020da270(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_0212b6e0 + 0x30);
    s32 t1 = *(u32 *)((u8 *)data_0212b6e0 + 0x34);
    *(u32 *)((u8 *)data_0212b6e0 + 0x2c) = 0;
    if (t0 != 0) {
        *(u32 *)((u8 *)data_0212b6e0 + 0x30) = 0;
        ((s32 (*)())t0)(p0, t1, data_0212b6e0, 0);
    }
}

#pragma thumb reset
