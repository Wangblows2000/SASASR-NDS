/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02109248[];
s32 func_020ce1a4();
s32 func_020cd8e8();

void __sinit_020ebddc(void) {
    *(u32 *)((u8 *)data_02109248 + 0xc) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_02109248 + 0x8));
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_02109248 + 0x4));
    *(u32 *)data_02109248 = t1;
}

#pragma thumb reset
