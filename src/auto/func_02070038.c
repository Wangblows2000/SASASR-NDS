/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf78[];

void func_02070038(void) {
    if (*(u32 *)((u8 *)data_0211bf78 + 0x8) == 4) {
        *(u32 *)((u8 *)data_0211bf78 + 0x8) = 5;
    }
}

#pragma thumb reset
