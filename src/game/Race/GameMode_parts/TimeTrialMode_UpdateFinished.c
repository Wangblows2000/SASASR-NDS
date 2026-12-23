#include <nitro/types.h>
#include "base.h"

typedef struct GameMode GameMode;
typedef struct TimeTrialMode TimeTrialMode;

typedef s32 fx32;

struct GameMode {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 previousTimer;  /* race timer of the last frame, frames */
};

struct TimeTrialMode {
    /* 000 */ GameMode base;
    /* 008 */ u8 resultsSaved;
};

#define G32(o) (*(u32 *)(gGameData + (o)))
#define GS32(o) (*(s32 *)(gGameData + (o)))
#define G8(o) (*(u8 *)(gGameData + (o)))

extern u8 *gRace;
extern u8 *gGameData;
extern void *gLeaderboardTimes;

u8 *Race_GetLocalRacer(void *);
void ResultsPanel_Update(void *, s32);
fx32 FX_Mul(fx32 a, fx32 b);
u8 SaveData_IsStaffTimeBeaten(void *, u8);
u32 TrackTimes_GetBestTotal(void *, u8);
u32 TrackTimes_GetBestLap(void *, u8);
void *Racer_GetGhostData(u8 *racer);
u32 Racer_GetGhostDataSize(u8 *racer);
void TrackTimes_SetBestLap(void *, u8, u32);
void TrackTimes_SetBestLapCharacter(void *, u8, u8);
void TrackTimes_SetBestLapLicense(void *, u8, u8);
void TrackTimes_SetBestTotal(void *, u8, u32);
void TrackTimes_SetBestTotalCharacter(void *, u8, u8);
void TrackTimes_SetBestTotalLicense(void *, u8, u8);
u32 TrackTimes_GetStaffTotal(void *, u8);
void SaveData_SetStaffTimeBeaten(void *, u8);
void SaveData_UnlockChallenge(void *, s32);
BOOL SaveData_AreAllStaffTimesBeaten(void *);
void MI_CpuCopy(const void *src, void *dst, u32 n);
void SaveData_SetTimeTrialCompleted(void *, u8);
u32 LeaderboardTimes_GetBestLap(void *, s32);
void LeaderboardTimes_SetBestLap(void *, s32, u32);
void LeaderboardTimes_SetCharacter(void *, s32, s32);
void LeaderboardTimes_SetUploadPending(void *, u8, s32);

#pragma thumb on

void TimeTrialMode_UpdateFinished(TimeTrialMode *o)
{
    u8 *racer;
    u32 best;
    void *data;
    u32 size;
    u8 idx;
    u32 v;
    u32 sum;
    s32 i;
    s32 n;
    s32 id;

    racer = Race_GetLocalRacer(gRace);
    ResultsPanel_Update(*(void **)(gRace + 0x58), 0);
    best = G32(0xbec);
    if (G32(0xbf0) < best) {
        best = G32(0xbf0);
    }
    if (G32(0xbf4) < best) {
        best = G32(0xbf4);
    }
    FX_Mul(*(u32 *)(racer + 0x7b8) / (best / 60), 0x399a);
    if (!o->resultsSaved) {
        u8 *save;
        u8 *race;
        save = gGameData + 0x58;
        idx = G32(0xbd8);
        race = gGameData + 0xacc;
        race[0x11c] = SaveData_IsStaffTimeBeaten(gGameData + 0x174, idx);
        G32(0xbdc) = TrackTimes_GetBestTotal(save, idx);
        G32(0xbe0) = TrackTimes_GetBestLap(save, idx);
        data = Racer_GetGhostData(racer);
        size = Racer_GetGhostDataSize(racer);
        G8(0x1485) = idx;
        if (*(s32 *)(racer + 0xac0) >= GS32(0xb10) && GS32(0xb08) == 1) {
            v = TrackTimes_GetBestLap(save, idx);
            if (best < v || v == 0) {
                TrackTimes_SetBestLap(save, idx, best);
                TrackTimes_SetBestLapCharacter(save, idx, *(u32 *)(racer + 0x83c));
                TrackTimes_SetBestLapLicense(save, idx, G8(0x1484) + 1);
            }
            race = gGameData + 0xacc;
            n = *(s32 *)(race + 0x44);
            if (n > 5) {
                n = 5;
            }
            sum = 0;
            for (i = 0; i < n; i++) {
                sum += ((u32 *)(race + 0x120))[i];
            }
            v = TrackTimes_GetBestTotal(save, idx);
            if (sum < v || v == 0) {
                TrackTimes_SetBestTotal(save, idx, sum);
                TrackTimes_SetBestTotalCharacter(save, idx, *(u32 *)(racer + 0x83c));
                TrackTimes_SetBestTotalLicense(save, idx, G8(0x1484) + 1);
            }
            if (sum < TrackTimes_GetStaffTotal(save, idx)) {
                SaveData_SetStaffTimeBeaten(gGameData + 0x174, idx);
                SaveData_UnlockChallenge(gGameData + 0x174, 0xc);
                if (SaveData_AreAllStaffTimesBeaten(gGameData + 0x174)) {
                    SaveData_UnlockChallenge(gGameData + 0x174, 0xd);
                }
            }
        }
        {
            u16 *rec = (u16 *)(gGameData + 0xc08);
            *rec = size;
            MI_CpuCopy(data, rec + 1, size);
        }
        o->resultsSaved = 1;
    }
    if (GS32(0xb08) == 1) {
        SaveData_SetTimeTrialCompleted(gGameData + 0x174, G32(0xbd8));
    }
    if (gLeaderboardTimes != NULL && racer != NULL && GS32(0xb08) == 1) {
        id = GS32(0xbd8);
        v = LeaderboardTimes_GetBestLap(gLeaderboardTimes, id);
        if (v == 0 || v > best) {
            LeaderboardTimes_SetBestLap(gLeaderboardTimes, id, best);
            LeaderboardTimes_SetCharacter(gLeaderboardTimes, id, *(s32 *)(racer + 0x83c));
            LeaderboardTimes_SetUploadPending(gLeaderboardTimes, id, 1);
            TrackTimes_GetBestTotal(gGameData + 0x58, id);
        }
    }
}
#pragma thumb reset
