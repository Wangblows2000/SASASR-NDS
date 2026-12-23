#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_0205280c;

extern u8 *gGameData;
void GameData_SetLicenseDataDirty(u8 *);

#pragma thumb on
void Script_SetLapCount(void *unused, UnkReq_0205280c *o)
{
    u8 v = o->fc[0];
    if (v != gGameData[0x121]) {
        gGameData[0x121] = v;
        GameData_SetLicenseDataDirty(gGameData);
    }
}
#pragma thumb reset
