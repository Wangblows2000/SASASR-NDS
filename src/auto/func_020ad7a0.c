/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad7a0(s32 p0, s32 p1) {
    return ((s32)(((s32)p0 - (s32)p1) << 0x10) >> 0x10);
}

#pragma thumb reset
