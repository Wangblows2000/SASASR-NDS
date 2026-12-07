/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210909c[];
s32 func_020ce1a4();
s32 func_020cd8e8();

void __sinit_020ebd7c(void) {
    *(u32 *)((u8 *)data_0210909c + 0x8) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_0210909c + 0x4));
    s32 t1 = func_020cd8e8(t0, *(u32 *)data_0210909c);
    *(u32 *)((u8 *)data_0210909c + 0xc) = t1;
}

#pragma thumb reset
