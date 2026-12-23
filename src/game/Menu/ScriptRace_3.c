#include <nitro/types.h>
#include "game/Menu/ScriptRace.h"
#include "engine/Script/ScriptVm.h"
#include "game/Mission/MissionResult.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Results/RaceResults.h"
#include "game/Results/SegaMiles.h"
#include "game/Save/GameData.h"

typedef struct UnkG_0204da00 UnkG_0204da00;
typedef struct UnkSub_0204da00 UnkSub_0204da00;

struct UnkSub_0204da00 { u8 pad[0x44]; s32 n; u8 pad48[0xd8]; s32 arr[5]; };

struct UnkG_0204da00 { u8 pad[0xacc]; UnkSub_0204da00 sub; };

#pragma thumb on
void ScriptRace_GetTotalTime(void *o, UnkMsg_0204da00 *m) {
    s32 sum;
    s32 i;
    s32 n;
    UnkSub_0204da00 *s;
    s = &(*(UnkG_0204da00 * *)&gGameData)->sub;
    n = s->n;
    if (n > 5) {
        n = 5;
    }
    sum = 0;
    for (i = 0; i < n; i++) {
        sum += s->arr[i];
    }
    ScriptVariant_SetUlong(m->f14, sum);
}

void ScriptRace_GetLapTime(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    s32 t1 = (*(u32 *)((u8 *)&gGameData) + 0xacc);
    s32 v2 = t1;
    if ((u32)t0 >= (u32)5) {
        v2 = 0;
    } else {
        v2 = *(u32 *)((u8 *)(v2 + (t0 << 2)) + 0x120);
    }
    ((s32 (*)())ScriptVariant_SetUlong)(((u8 *)p1 + 0x14), v2, v2);
}

void ScriptRace_GetCompletedLaps(s32 p0, s32 p1) {
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xc00));
}

void ScriptRace_AddTimeTrialRecord(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xc04) = (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xc04) + 0x1);
}

void ScriptRace_GetTimeTrialRecordCount(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xc04));
}

void ScriptRace_ClearTimeTrialRecordCount(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xc04) = 0;
}

void ScriptRace_GetPreviousBestTotal(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xbdc));
}

void ScriptRace_GetPreviousBestLap(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xbe0));
}

void ScriptRace_RemoveInactiveWinPlayers(void) {
    RaceResults_RemoveInactiveWinPlayers((RaceResults *)*(u32 *)((u8 *)&gRaceResults));
}

void ScriptRace_SetWinsEnabled(void *self, UnkStruct_0204db20 *c)
{
    (*(u8 * *)&gRaceResults)[0x20] = c->args[0] != 0;
}

void ScriptRace_GetRival(s32 p0, u8 *p1) {
    s32 t0 = Character_GetRival(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptRace_IsStarringMission(s32 p0, u8 *p1) {
    s32 t0 = MissionResult_IsStarringMission((void *)*(u32 *)((u8 *)&gMissionResult), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptRace_AwardMiles(void) {
    SegaMiles_Award();
}

void ScriptRace_GetMilesRate(s32 p0, u8 *p1) {
    s32 t0 = SegaMiles_GetRate(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t0);
}

void ScriptRace_IsGrandPrix(s32 p0, s32 p1) {
    s32 t0 = RaceResults_IsGrandPrix(*(u32 *)((u8 *)&gRaceResults));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptRace_HasNetError(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)((u8 *)&gRaceResults) + 0x34e));
}

void ScriptRace_IsStaffTimeBeaten(s32 p0, u8 *p1) {
    s32 t0 = SaveData_IsStaffTimeBeaten((u8 *)(*(u32 *)((u8 *)&gGameData) + 0x174), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void ScriptRace_HadBeatenStaffTime(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xbe8));
}

void ScriptRace_ClearHadBeatenStaffTime(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xbe8) = 0;
}

#pragma thumb reset

