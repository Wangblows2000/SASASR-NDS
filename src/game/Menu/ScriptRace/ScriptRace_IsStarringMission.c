/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gMissionResult[];
s32 MissionResult_IsStarringMission();
s32 ScriptVariant_SetInt();

void ScriptRace_IsStarringMission(s32 p0, u8 *p1) {
    s32 t0 = MissionResult_IsStarringMission(*(u32 *)gMissionResult, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
