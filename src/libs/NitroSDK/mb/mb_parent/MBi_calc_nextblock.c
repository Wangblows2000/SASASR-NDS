/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MBi_calc_nextblock(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((u32)(s32)p1 <= (u32)(s32)p0) {
        v0 = (s32)p0;
    }
    return ((u32)(v0 << 0x10) >> 0x10);
}

#pragma thumb reset
