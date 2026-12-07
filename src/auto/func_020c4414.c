/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126100[];

void func_020c4414(void) {
    s32 t0 = *(u32 *)data_02126100;
    if (*(u32 *)((u8 *)*(u32 *)*(u32 *)data_02126100 + 0x14) == 0) {
        *(volatile u32 *)0x4000440 = 0;
        *(volatile u32 *)0x4000448 = 1;
        *(volatile u32 *)0x4000440 = 1;
    } else {
        *(u32 *)((u8 *)t0 + 0x10) = 0;
        *(u32 *)((u8 *)*(u32 *)data_02126100 + 0x2c) = 0;
        *(u32 *)((u8 *)*(u32 *)data_02126100 + 0x28) = 0;
    }
    *(u32 *)data_02126100 = 0;
}

#pragma thumb reset
