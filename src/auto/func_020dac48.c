/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6e0[];

void func_020dac48(void) {
    *(u32 *)((u8 *)data_0212b6e0 + 0x8) = *(u32 *)0x2fffc3c;
}

#pragma thumb reset
