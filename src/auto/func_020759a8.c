/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210d3e8[];

s32 func_020759a8(void) {
    return (s32)data_0210d3e8;
}

#pragma thumb reset
