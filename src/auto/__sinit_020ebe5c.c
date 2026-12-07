/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02109308[];
s32 func_020ce1a4();
s32 func_020cd8e8();
s32 func_0205603c();

void __sinit_020ebe5c(void) {
    *(u32 *)((u8 *)data_02109308 + 0x1c) = 0x3244;
    s32 t0 = func_020ce1a4(0x3244, *(u32 *)((u8 *)data_02109308 + 0x10));
    s32 t1 = func_020cd8e8(t0, *(u32 *)((u8 *)data_02109308 + 0x20));
    *(u32 *)((u8 *)data_02109308 + 0x28) = t1;
    s32 t2 = func_0205603c(*(u32 *)((u8 *)data_02109308 + 0x8));
    *(u32 *)((u8 *)data_02109308 + 0x14) = t2;
    s32 t3 = func_0205603c(*(u32 *)((u8 *)data_02109308 + 0x4));
    *(u32 *)((u8 *)data_02109308 + 0xc) = t3;
    s32 t4 = func_0205603c(*(u32 *)((u8 *)data_02109308 + 0x30));
    *(u32 *)((u8 *)data_02109308 + 0x34) = t4;
    s32 t5 = func_0205603c(*(u32 *)((u8 *)data_02109308 + 0x18));
    *(u32 *)((u8 *)data_02109308 + 0x2c) = t5;
}

#pragma thumb reset
