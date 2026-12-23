#include <nitro/types.h>
#include "game/Save/GameData.h"
#include "game/Race/GameMode.h"

typedef struct UnkRec_0201306c UnkRec_0201306c;

struct UnkRec_0201306c {
    u8 pad0[0xc];
    u8 fc;
};

static inline void Unlock_0201306c(void *o, s32 n)
{
    SaveData_UnlockChallenge(o, n);
    ((UnkRec_0201306c * (*)(void *, s32))GameData_GetLicense)(gGameData, ((s32 (*)(void *))GameData_GetCurrentLicenseIndex)(gGameData))->fc = n + 1;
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

s32 GameData_GetLicense(s32 p0, s32 p1) {
    return ((s32)((u8 *)p0 + 0x10) + ((s32)p1 * 0x18));
}

s32 GameData_GetCurrentLicenseIndex(s32 p0, s32 p1) {
    return *(u8 *)((u8 *)p0 + 0x1484);
}

BOOL SaveData_IsChallengeUnlocked(u8 *o, s32 i)
{
    if (i < 0x32) {
        if ((u8)((o[0x3d + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 SaveData_GetMissionRank(s32 p0, s32 p1) {
    if ((s32)p1 < 0x37) {
        return ((u32)(*(u8 *)((u8 *)((s32)p0 + (s32)p1) + 0x6) << 0x15) >> 0x18);
    }
    return 0;
}

s32 SaveData_GetCupRank(s32 p0, s32 p1) {
    if ((s32)p1 < 6) {
        return ((u32)(*(u8 *)((u8 *)p0 + (s32)p1) << 0x15) >> 0x18);
    }
    return 0;
}

BOOL SaveData_IsCupUnlocked(u8 *o, s32 i)
{
    if (i < 6) {
        if (o[i] & 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 SaveData_GetTotalStars(u8 *o)
{
    s32 sum = 0;
    s32 i;
    for (i = 0; i < 0x37; i++) {
        sum += o[i + 6] >> 3;
    }
    return sum;
}

s32 SaveData_GetOwnedTrackBits(s32 p0) {
    return (s32)((u8 *)p0 + 0x47);
}

BOOL SaveData_IsRacerOwned(u8 *o, s32 i)
{
    if (i < 0x14) {
        if ((u8)((o[0x44 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL SaveData_IsTrackOwned(u8 *o, s32 i)
{
    if (i < 0x18) {
        if ((u8)((o[0x47 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL SaveData_IsMusicOwned(u8 *o, s32 i)
{
    if (i < 0x18) {
        if ((u8)((o[0x4a + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL SaveData_IsMissionUnlocked(u8 *o, s32 i)
{
    if (i < 0x37) {
        if (o[i + 6] & 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 SaveData_IsMissionPassed(s32 p0, s32 p1) {
    if ((s32)p1 < 0x37) {
        if ((2 & *(u8 *)((u8 *)((s32)p0 + (s32)p1) + 0x6)) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 SaveData_IsMissionPlayed(s32 p0, s32 p1) {
    if ((s32)p1 < 0x37) {
        if ((4 & *(u8 *)((u8 *)((s32)p0 + (s32)p1) + 0x6)) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset

static inline BOOL Bit1(u8 *o, s32 i)
{
    if (i < 0x37) {
        return (o[i + 6] & 2) ? TRUE : FALSE;
    }
    return FALSE;
}

#pragma thumb on

BOOL SaveData_AreAllMissionsPassed(u8 *o)
{
    s32 i;
    for (i = 0; i < 0x37; i++) {
        if (!Bit1(o, i)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset

