#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_02052790;

extern u8 *gGameData;
void GameData_SetLicenseDataDirty(u8 *);

#pragma thumb on
void Script_SetControlMethod(void *unused, UnkReq_02052790 *o)
{
    u8 v = o->fc[0];
    if (v != gGameData[0x11d]) {
        gGameData[0x11d] = v;
        GameData_SetLicenseDataDirty(gGameData);
    }
}
#pragma thumb reset
