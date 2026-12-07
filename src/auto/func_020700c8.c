/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf78[];

void func_020700c8(void) {
    *(u32 *)((u8 *)data_0211bf78 + 0x8) = 0xb;
}

#pragma thumb reset
