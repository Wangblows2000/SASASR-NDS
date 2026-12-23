/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 ScriptVariant_SetUlong();

void ScriptRace_GetCompletedLaps(s32 p0, s32 p1) {
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), *(u32 *)((u8 *)*(u32 *)gGameData + 0xc00));
}

#pragma thumb reset
