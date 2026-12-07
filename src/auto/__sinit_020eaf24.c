/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02104fa8[];
s32 func_020ce1a4();
s32 func_020cd8e8();
extern u8 data_02114d80[];

void __sinit_020eaf24(void) {
    *(u32 *)((u8 *)data_02104fa8 + 0xc) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)data_02104fa8);
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_02104fa8 + 0x14));
    *(u32 *)((u8 *)data_02104fa8 + 0x10) = t1;
    *(u32 *)data_02114d80 = 0xa000;
}

#pragma thumb reset
