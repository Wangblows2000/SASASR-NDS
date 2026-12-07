/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf8c[];

s32 func_020759d4(void) {
    return *(u32 *)data_0211bf8c;
}

#pragma thumb reset
