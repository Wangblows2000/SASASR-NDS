/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211ecf0[];

s32 func_0207903c(void) {
    return *(u32 *)((u8 *)data_0211ecf0 + 0x2c);
}

#pragma thumb reset
