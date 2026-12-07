/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02109944[];
s32 func_020ce1a4();
s32 func_020cd8e8();

void __sinit_020ebf84(void) {
    *(u32 *)((u8 *)data_02109944 + 0x4) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_02109944 + 0x8));
    s32 t1 = func_020cd8e8(t0, *(u32 *)data_02109944);
    *(u32 *)((u8 *)data_02109944 + 0xc) = t1;
}

#pragma thumb reset
