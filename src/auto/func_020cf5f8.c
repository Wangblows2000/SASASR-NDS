/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cfe80();
extern u8 data_02129504[];
extern u8 data_021027c0[];

void func_020cf5f8(void) {
    s32 t0 = func_020cfe80();
    *(u32 *)((u8 *)data_02129504 + 0xc) = t0;
    *(u32 *)((u8 *)data_02129504 + 0x8) = (*(u16 *)((u8 *)data_021027c0 + (((s32)t0 >> 4) << 1)) << 0xc);
}

#pragma thumb reset
