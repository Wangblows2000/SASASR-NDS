#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_020527e4;

extern u8 *gGameData;
void GameData_SetLicenseDataDirty(u8 *);

#pragma thumb on
void Script_SetRacerCount(void *unused, UnkReq_020527e4 *o)
{
    u8 v = o->fc[0];
    if (v != gGameData[0x120]) {
        gGameData[0x120] = v;
        GameData_SetLicenseDataDirty(gGameData);
    }
}
#pragma thumb reset
