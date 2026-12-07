/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021092d4[];
s32 func_020ce1a4();
s32 func_020cd8e8();

void __sinit_020ebe1c(void) {
    *(u32 *)((u8 *)data_021092d4 + 0xc) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_021092d4 + 0x8));
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_021092d4 + 0x4));
    *(u32 *)data_021092d4 = t1;
}

#pragma thumb reset
