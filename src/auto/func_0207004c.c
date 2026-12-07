/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf78[];
s32 func_020758ec();

void func_0207004c(void) {
    s32 t0 = *(u32 *)((u8 *)data_0211bf78 + 0x4);
    if (t0 != 0) {
        func_020758ec(1, t0, 0);
        *(u32 *)((u8 *)data_0211bf78 + 0x4) = 0;
    }
    s32 t1 = *(u32 *)data_0211bf78;
    if (t1 != 0) {
        func_020758ec(1, t1, 0);
        *(u32 *)data_0211bf78 = 0;
    }
}

#pragma thumb reset
