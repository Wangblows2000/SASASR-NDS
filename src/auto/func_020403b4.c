/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117614[];

s32 func_020403b4(void) {
    return *(u32 *)((u8 *)data_02117614 + 0x14);
}

#pragma thumb reset
