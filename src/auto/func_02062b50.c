/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02062b50(s32 p0, s32 p1, s32 p2) {
    return ((u32)(((s32)p0 + ((s32)((s32)p2 * ((s32)p1 - (s32)p0)) >> 0xc)) << 0x18) >> 0x18);
}

#pragma thumb reset
