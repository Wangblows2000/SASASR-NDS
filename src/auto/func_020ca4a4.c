/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02128fac[];

s32 func_020ca4a4(void) {
    return (s32)data_02128fac;
}

#pragma thumb reset
