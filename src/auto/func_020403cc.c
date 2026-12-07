/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117614[];

s32 func_020403cc(void) {
    return *(u8 *)data_02117614;
}

#pragma thumb reset
