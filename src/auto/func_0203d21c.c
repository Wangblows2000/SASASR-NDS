/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021151f0[];

void func_0203d21c(void) {
    *(u32 *)((u8 *)data_021151f0 + 0x18) = 1;
}

#pragma thumb reset
