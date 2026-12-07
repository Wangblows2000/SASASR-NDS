/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf78[];

void func_020700b0(void) {
    *(u32 *)((u8 *)data_0211bf78 + 0x8) = 7;
}

#pragma thumb reset
