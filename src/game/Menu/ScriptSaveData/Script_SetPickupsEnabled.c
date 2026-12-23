#include <nitro/types.h>

#pragma thumb on

extern u8 *gGameData;
void GameData_SetLicenseDataDirty(u8 *p);

void Script_SetPickupsEnabled(s32 p0, u8 *p1) {
    u8 v = **(u32 **)(p1 + 0xc);
    if (v != gGameData[0x123]) {
        gGameData[0x123] = v;
        GameData_SetLicenseDataDirty(gGameData);
    }
}

#pragma thumb reset
