/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fa970[];

s32 func_0206c26c(s32 p0) {
    return ((s32)data_020fa970 + ((s32)p0 << 4));
}

#pragma thumb reset
