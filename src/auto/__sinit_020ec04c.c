/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210a224[];
s32 func_020ce1a4();
s32 func_020cd8e8();
s32 func_0205603c();

void __sinit_020ec04c(void) {
    *(u32 *)data_0210a224 = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_0210a224 + 0x38));
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_0210a224 + 0x34));
    *(u32 *)((u8 *)data_0210a224 + 0x30) = t1;
    s32 t2 = func_0205603c(*(u32 *)((u8 *)data_0210a224 + 0x1c));
    *(u32 *)((u8 *)data_0210a224 + 0x18) = t2;
}

#pragma thumb reset
