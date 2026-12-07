/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210a134[];
s32 func_020ce1a4();
s32 func_020cd8e8();
s32 func_0205603c();

void __sinit_020ec024(void) {
    *(u32 *)data_0210a134 = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_0210a134 + 0x14));
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_0210a134 + 0x10));
    *(u32 *)((u8 *)data_0210a134 + 0xc) = t1;
    s32 t2 = func_0205603c(*(u32 *)((u8 *)data_0210a134 + 0x4));
    *(u32 *)((u8 *)data_0210a134 + 0x8) = t2;
}

#pragma thumb reset
