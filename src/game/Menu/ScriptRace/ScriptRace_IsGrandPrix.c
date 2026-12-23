/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRaceResults[];
s32 RaceResults_IsGrandPrix();
s32 ScriptVariant_SetInt();

void ScriptRace_IsGrandPrix(s32 p0, s32 p1) {
    s32 t0 = RaceResults_IsGrandPrix(*(u32 *)gRaceResults);
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
