/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];

s32 LeaderboardTimes_GetBestLap(s32 p0, s32 p1) {
    if ((u32)(s32)p1 >= (u32)0x18) {
        return 0;
    }
    s32 t0 = (*(u32 *)gGameData + 0x126);
    if (t0 == 0) {
        return 0;
    }
    return *(u16 *)((u8 *)t0 + ((s32)p1 << 1));
}

#pragma thumb reset
