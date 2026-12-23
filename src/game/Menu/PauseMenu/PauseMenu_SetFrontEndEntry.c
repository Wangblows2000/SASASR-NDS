#include <nitro/types.h>

typedef struct {
    u8 pad0[0x174];
    u8 f174[0xb08 - 0x174];
    s32 fb08;
} UnkG_02008c00;

typedef struct {
    u8 pad0[0x60];
    void *f60;
} UnkH_02008c00;

typedef struct {
    u8 pad0[8];
    u32 f8;
} Obj_02008c00;

extern void *data_027e018c;
extern UnkG_02008c00 *gGameData;
extern UnkH_02008c00 *gRace;
extern s32 gFrontEndEntryPoint;
extern s32 gFrontEndEntryOption;

BOOL NetManager_GetWfsShare(void *);
BOOL MissionTutorialMode_IsComplete(void);
void SaveData_UnlockChallenge(void *, s32);

#pragma thumb on

static inline void SetMode_02008c00(void)
{
    switch (gGameData->fb08) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        gFrontEndEntryPoint = 6;
        break;
    case 16:
        if (gRace->f60 != NULL && MissionTutorialMode_IsComplete()) {
            SaveData_UnlockChallenge(gGameData->f174, 0x1f);
        }
        gFrontEndEntryPoint = 10;
        break;
    default:
        gFrontEndEntryPoint = 10;
        break;
    }
}
void PauseMenu_SetFrontEndEntry(Obj_02008c00 *o)
{
    if (NetManager_GetWfsShare(data_027e018c)) {
        gFrontEndEntryPoint = 4;
    } else {
        SetMode_02008c00();
    }
    switch (o->f8) {
    case 0:
        gFrontEndEntryOption = 0;
        break;
    case 1:
    case 2:
        gFrontEndEntryOption = 1;
        break;
    case 3:
        gFrontEndEntryOption = 2;
        break;
    }
}

#pragma thumb reset
