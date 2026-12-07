/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103adc[];
s32 func_020ce1a4();
s32 func_020cd8e8();

void __sinit_020ea774(void) {
    *(u32 *)((u8 *)data_02103adc + 0xc) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)data_02103adc);
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_02103adc + 0x4));
    *(u32 *)((u8 *)data_02103adc + 0x8) = t1;
}

#pragma thumb reset
