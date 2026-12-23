#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_02052834;

extern u8 *gGameData;
void GameData_SetLicenseDataDirty(u8 *);

#pragma thumb on
void Script_SetAiDifficulty(void *unused, UnkReq_02052834 *o)
{
    u8 v = o->fc[0];
    if (v != gGameData[0x122]) {
        gGameData[0x122] = v;
        GameData_SetLicenseDataDirty(gGameData);
    }
}
#pragma thumb reset
