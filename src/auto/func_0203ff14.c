/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117614[];

s32 func_0203ff14(void) {
    return *(u8 *)((u8 *)data_02117614 + 0x3);
}

#pragma thumb reset
