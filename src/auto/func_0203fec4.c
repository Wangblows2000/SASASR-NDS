/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117614[];

void func_0203fec4(void) {
    *(u32 *)((u8 *)data_02117614 + 0xc) = 0;
    *(u32 *)((u8 *)data_02117614 + 0x10) = 0;
    *(u32 *)((u8 *)data_02117614 + 0x8) = 0;
    *(u8 *)((u8 *)data_02117614 + 0x1) = 0;
    *(u8 *)((u8 *)data_02117614 + 0x3) = 0;
    *(u32 *)((u8 *)data_02117614 + 0x14) = 0;
    *(u32 *)((u8 *)data_02117614 + 0x4) = 0;
    *(u32 *)((u8 *)data_02117614 + 0x18) = 0;
    *(u8 *)data_02117614 = 0;
}

#pragma thumb reset
