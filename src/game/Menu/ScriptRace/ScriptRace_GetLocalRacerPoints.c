/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRaceResults[];
s32 RaceResults_GetCurrent();
s32 ResultList_GetCount();
s32 ResultList_GetRank();
s32 RaceResults_GetPointsForRank();
s32 ScriptVariant_SetUlong();

void ScriptRace_GetLocalRacerPoints(s32 p0, s32 p1) {
    s32 t0 = RaceResults_GetCurrent(*(u32 *)gRaceResults);
    s32 t1 = ResultList_GetCount();
    s32 t2 = ResultList_GetRank(t0, 0);
    s32 t3 = RaceResults_GetPointsForRank(t1, t2);
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t3);
}

#pragma thumb reset
