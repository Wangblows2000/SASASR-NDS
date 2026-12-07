/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120228[];

void func_0207c410(void) {
    *(u8 *)((u8 *)*(u32 *)data_02120228 + 0x18) = 1;
}

#pragma thumb reset
