#include <nitro/types.h>
#ifdef PLATFORM_DC
#include "local_session.h"
#endif
#include "game/Results/SegaMiles.h"
#include "game/Menu/ScriptRace.h"
#include "game/Mission/MissionResult.h"
#include "game/Race/GameMode.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"

typedef struct UnkG_0204afd8 UnkG_0204afd8;

struct UnkG_0204afd8 {
    u8 pad0[0x10];
    License slots[1];
    u8 pad28[0x174 - 0x28];
    u8 f174[0xb08 - 0x174];
    u32 fb08;
    u8 padb0c[0xc04 - 0xb0c];
    u8 fc04;
    u8 padc05[0x1484 - 0xc05];
    u8 f1484;
};

#pragma thumb on

void SegaMiles_Award(void) {
    u32 t;

    switch ((*(UnkG_0204afd8 * *)&gGameData)->fb08) {
    case 0:
        if (gRaceResults->raceCount == 4) {
            u32 s = 0;
            s += ((u32 (*)(void *))RaceResults_GetDistance)(gRaceResults) / 10 * 10;
            s += RaceResults_GetRivalsBeaten((s32)gRaceResults) * 1000;
            t = s + RaceResults_GetCupBonus((UnkStruct_0201fc08_RaceResults_GetCupBonus *)gRaceResults) * 100;
        } else {
            u32 s = 0;
            void *a;
            s += ((u32 (*)(void *))RaceResults_GetDistance)(gRaceResults) / 10 * 10;
            s += RaceResults_GetRivalsBeaten((s32)gRaceResults) * 1000;
            a = (void *)ResultList_GetCount((u8 *)RaceResults_GetCurrent((s32)gRaceResults));
            t = s + RaceResults_GetPointsForRank((u32)a, (u32)((void * (*)(void *, u32))ResultList_GetRank)((void *)RaceResults_GetCurrent((s32)gRaceResults), 0)) * 100;
        }
        break;
    case 1: {
        u32 s = 0;
        s += ((u32 (*)(void *))RaceResults_GetDistance)(gRaceResults) / 10 * 10;
        t = s + (*(UnkG_0204afd8 * *)&gGameData)->fc04 * 2000;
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
        a = MissionResult_GetMissionId((*(void * *)&gMissionResult));
        b = MissionResult_GetStars((*(void * *)&gMissionResult));
        t += MissionResult_GetDistance((*(void * *)&gMissionResult)) / 10 * 10;
        t += (b != 0 && MissionResult_IsStarringMission((*(void * *)&gMissionResult), a)) ? 20000 : b * 1000;
        break;
    }
    case 12:
    case 13:
    case 14: {
        u32 s = 0;
        void *a;
        s += ((u32 (*)(void *))RaceResults_GetDistance)(gRaceResults) / 10 * 10;
        s += RaceResults_GetRivalsBeaten((s32)gRaceResults) * 1000;
        a = (void *)ResultList_GetCount((u8 *)RaceResults_GetCurrent((s32)gRaceResults));
#ifdef PLATFORM_DC
        t = s + RaceResults_GetPointsForRank((u32)a, ResultList_GetRank((u8 *)RaceResults_GetCurrent((s32)gRaceResults), LocalSession_BestHuman())) * 100;
#else
        t = s + RaceResults_GetPointsForRank((u32)a, (u32)((void * (*)(void *, u32))ResultList_GetRank)((void *)RaceResults_GetCurrent((s32)gRaceResults), 0)) * 100;
#endif
        break;
    }
    case 15:
    default:
        t = 0;
        break;
    }
    License_AddSegaMiles((u8 *)&(*(UnkG_0204afd8 * *)&gGameData)->slots[(*(UnkG_0204afd8 * *)&gGameData)->f1484], t);
    License_AddRacePoints(&(*(UnkG_0204afd8 * *)&gGameData)->slots[(*(UnkG_0204afd8 * *)&gGameData)->f1484], t);
    SaveData_UnlockRankChallenges((*(UnkG_0204afd8 * *)&gGameData)->f174, (*(UnkG_0204afd8 * *)&gGameData)->slots[(*(UnkG_0204afd8 * *)&gGameData)->f1484].racePoints);
}

s32 SegaMiles_GetRate(u32 h) {
    switch (h) {
    case 0xa36d42b8:
        return 10;
    case 0x1c0eaf2a:
        return 1000;
    case 0x9e5da59f:
        return 100;
    case 0x9268bb0c:
        return 10;
    case 0x36b4a272:
        return 1000;
    case 0x6bb70469:
        return 100;
    case 0xccebb014:
        return 10;
    case 0x81642969:
        return 2000;
    case 0xcbfb3c04:
        return 10;
    case 0x340ccb3c:
        return 1000;
    case 0x7cbe9d94:
        return 1000;
    case 0x95415fe2:
        return 10;
    case 0x1acfd45b:
        return 1000;
    case 0xdcedabee:
        return 100;
    default:
        return 1;
    }
}
#pragma thumb reset

