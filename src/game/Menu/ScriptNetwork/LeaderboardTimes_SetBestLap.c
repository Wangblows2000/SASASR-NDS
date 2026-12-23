/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 GameData_SetLicenseDataDirty();

s32 LeaderboardTimes_SetBestLap(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 >= (u32)0x18) {
        return 0;
    }
    s32 t0 = (*(u32 *)gGameData + 0x126);
    if (t0 == 0) {
        return 0;
    }
    *(u16 *)((u8 *)t0 + ((s32)p1 << 1)) = p2;
    GameData_SetLicenseDataDirty(*(u32 *)gGameData, p1, p2, gGameData);
    return 1;
}

#pragma thumb reset
