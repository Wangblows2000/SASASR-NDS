/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 SaveData_SetBit();
s32 SaveData_ClearBit();
s32 GameData_SetLicenseDataDirty();

void LeaderboardTimes_SetUploadPending(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        s32 t0 = *(u32 *)gGameData;
        s32 t1 = (*(u32 *)gGameData + 0x126);
        if (t1 != 0) {
            if ((s32)p2 != 0) {
                SaveData_SetBit((t0 + 0x174), p1, (t1 + 0x48), (t1 + 0x48));
            } else {
                SaveData_ClearBit((t0 + 0x174), p1, (t1 + 0x48), (t1 + 0x48));
            }
            GameData_SetLicenseDataDirty(*(u32 *)gGameData);
        }
    }
}

#pragma thumb reset
