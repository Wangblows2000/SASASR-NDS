/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212047c[];

s32 func_02091a94(s32 p0) {
    return ((s32)data_0212047c + ((s32)p0 << 2));
}

#pragma thumb reset
