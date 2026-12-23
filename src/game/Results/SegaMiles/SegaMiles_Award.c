#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u32 f14;
} UnkSlot_0204afd8;

typedef struct {
    u8 pad0[0x10];
    UnkSlot_0204afd8 slots[1];
    u8 pad28[0x174 - 0x28];
    u8 f174[0xb08 - 0x174];
    u32 fb08;
    u8 padb0c[0xc04 - 0xb0c];
    u8 fc04;
    u8 padc05[0x1484 - 0xc05];
    u8 f1484;
} UnkG_0204afd8;

typedef struct {
    u8 pad0[0x338];
    s32 f338;
} UnkObj_0204afd8;

extern UnkG_0204afd8 *gGameData;
extern UnkObj_0204afd8 *gRaceResults;
extern void *gMissionResult;

u32 RaceResults_GetDistance(void *o);
u32 RaceResults_GetRivalsBeaten(void *o);
u32 RaceResults_GetCupBonus(void *o);
void *RaceResults_GetCurrent(void *o);
void *ResultList_GetCount(void *p);
void *ResultList_GetRank(void *p, u32 a);
u32 RaceResults_GetPointsForRank(void *a, void *b);
u32 MissionResult_GetMissionId(void *o);
u32 MissionResult_GetStars(void *o);
s32 MissionResult_GetDistance(void *o);
BOOL MissionResult_IsStarringMission(void *o, u32 a);
void License_AddSegaMiles(void *p, u32 t);
void License_AddRacePoints(void *p, u32 t);
void SaveData_UnlockRankChallenges(void *p, u32 a);

void SegaMiles_Award(void) {
    u32 t;

    switch (gGameData->fb08) {
    case 0:
        if (gRaceResults->f338 == 4) {
            u32 s = 0;
            s += RaceResults_GetDistance(gRaceResults) / 10 * 10;
            s += RaceResults_GetRivalsBeaten(gRaceResults) * 1000;
            t = s + RaceResults_GetCupBonus(gRaceResults) * 100;
        } else {
            u32 s = 0;
            void *a;
            s += RaceResults_GetDistance(gRaceResults) / 10 * 10;
            s += RaceResults_GetRivalsBeaten(gRaceResults) * 1000;
            a = ResultList_GetCount(RaceResults_GetCurrent(gRaceResults));
            t = s + RaceResults_GetPointsForRank(a, ResultList_GetRank(RaceResults_GetCurrent(gRaceResults), 0)) * 100;
        }
        break;
    case 1: {
        u32 s = 0;
        s += RaceResults_GetDistance(gRaceResults) / 10 * 10;
        t = s + gGameData->fc04 * 2000;
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11: {
        u32 a;
        u32 b;
        t = 0;
        a = MissionResult_GetMissionId(gMissionResult);
        b = MissionResult_GetStars(gMissionResult);
        t += MissionResult_GetDistance(gMissionResult) / 10 * 10;
        t += (b != 0 && MissionResult_IsStarringMission(gMissionResult, a)) ? 20000 : b * 1000;
        break;
    }
    case 12:
    case 13:
    case 14: {
        u32 s = 0;
        void *a;
        s += RaceResults_GetDistance(gRaceResults) / 10 * 10;
        s += RaceResults_GetRivalsBeaten(gRaceResults) * 1000;
        a = ResultList_GetCount(RaceResults_GetCurrent(gRaceResults));
        t = s + RaceResults_GetPointsForRank(a, ResultList_GetRank(RaceResults_GetCurrent(gRaceResults), 0)) * 100;
        break;
    }
    case 15:
    default:
        t = 0;
        break;
    }
    License_AddSegaMiles(&gGameData->slots[gGameData->f1484], t);
    License_AddRacePoints(&gGameData->slots[gGameData->f1484], t);
    SaveData_UnlockRankChallenges(gGameData->f174, gGameData->slots[gGameData->f1484].f14);
}

#pragma thumb reset
