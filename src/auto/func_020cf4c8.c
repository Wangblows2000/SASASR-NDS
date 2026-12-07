/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cfe70();
extern u8 data_02129504[];
extern u8 data_021027d0[];
extern u8 data_021027d2[];
extern u8 data_021027d4[];

void func_020cf4c8(void) {
    s32 t0 = func_020cfe70();
    *(u32 *)((u8 *)data_02129504 + 0x14) = t0;
    *(u32 *)((u8 *)data_02129504 + 0x4) = (*(u16 *)((u8 *)data_021027d0 + (t0 * 6)) << 0xc);
    *(u32 *)((u8 *)data_02129504 + 0x18) = (*(u16 *)((u8 *)data_021027d2 + (t0 * 6)) << 0xc);
    *(u32 *)((u8 *)data_02129504 + 0x1c) = (*(u16 *)((u8 *)data_021027d4 + (t0 * 6)) << 0xc);
}

#pragma thumb reset
