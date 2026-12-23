/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SendAppReliable();
s32 gti2SendAppUnreliable();

void gti2Send(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p3 != 0) {
        gti2SendAppReliable();
        return;
    }
    gti2SendAppUnreliable();
}

#pragma thumb reset
