/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 GameData_ResetRaceSetup();

void ScriptRace_ResetSetup(void) {
    GameData_ResetRaceSetup(*(u32 *)gGameData);
}

#pragma thumb reset
