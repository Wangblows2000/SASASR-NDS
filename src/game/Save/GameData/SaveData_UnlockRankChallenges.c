#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u8 fc;
} UnkRec_0201306c;

extern u32 kLicenseRankMiles[];
extern void *gGameData;

void SaveData_UnlockChallenge(void *o, s32 n);
s32 GameData_GetCurrentLicenseIndex(void *g);
UnkRec_0201306c *GameData_GetLicense(void *g, s32 idx);

static inline void Unlock_0201306c(void *o, s32 n)
{
    SaveData_UnlockChallenge(o, n);
    GameData_GetLicense(gGameData, GameData_GetCurrentLicenseIndex(gGameData))->fc = n + 1;
}

#pragma thumb on

void SaveData_UnlockRankChallenges(void *o, u32 t)
{
    if (t >= kLicenseRankMiles[1]) {
        Unlock_0201306c(o, 0);
    }
    if (t >= kLicenseRankMiles[2]) {
        Unlock_0201306c(o, 1);
    }
    if (t >= kLicenseRankMiles[3]) {
        Unlock_0201306c(o, 2);
    }
    if (t >= kLicenseRankMiles[4]) {
        Unlock_0201306c(o, 3);
    }
    if (t >= kLicenseRankMiles[5]) {
        Unlock_0201306c(o, 4);
    }
    if (t >= kLicenseRankMiles[6]) {
        Unlock_0201306c(o, 5);
    }
}

#pragma thumb reset
