/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RaceResults_GetWinRank();

void RaceResults_GetStandingWinRank(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((u32)(s32)p1 < (u32)*(u32 *)((u8 *)p0 + 0x1ac)) {
        v0 = *(u32 *)((u8 *)((s32)p0 + (v0 << 5)) + 0x1cc);
    } else {
        v0 = 0;
    }
    RaceResults_GetWinRank(p0, v0);
}

#pragma thumb reset
