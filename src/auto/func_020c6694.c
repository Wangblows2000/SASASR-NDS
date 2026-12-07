/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021263a4[];

void func_020c6694(void) {
    *(u32 *)((u8 *)data_021263a4 + 0x8) = 0;
    *(u32 *)data_021263a4 = 0;
    *(u32 *)((u8 *)data_021263a4 + 0x4) = 0;
}

#pragma thumb reset
