/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b7c[];

void func_020b5558(void) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02121b7c + 0x4) + 0x12d4) = 0xaaa082;
}

#pragma thumb reset
