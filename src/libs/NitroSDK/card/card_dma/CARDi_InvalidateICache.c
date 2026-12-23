/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 IC_InvalidateAll();
s32 IC_InvalidateRange();

void CARDi_InvalidateICache(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 >= (u32)(s32)p2) {
        IC_InvalidateAll();
        return;
    }
    IC_InvalidateRange();
}

#pragma thumb reset
