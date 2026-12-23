/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 ScriptVariant_SetInt();

void ScriptRace_GetTimeTrialRecordCount(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)gGameData + 0xc04));
}

#pragma thumb reset
