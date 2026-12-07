/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210a0a8[];
s32 func_020ce1a4();
s32 func_020cd8e8();

void __sinit_020ec004(void) {
    *(u32 *)((u8 *)data_0210a0a8 + 0xc) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_0210a0a8 + 0x8));
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_0210a0a8 + 0x4));
    *(u32 *)data_0210a0a8 = t1;
}

#pragma thumb reset
