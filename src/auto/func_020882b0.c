/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212035c[];

s32 func_020882b0(void) {
    return *(u8 *)((u8 *)*(u32 *)data_0212035c + 0x1d);
}

#pragma thumb reset
