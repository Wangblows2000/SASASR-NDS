/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRaceResults[];
s32 RaceResults_RemoveInactiveWinPlayers();

void ScriptRace_RemoveInactiveWinPlayers(void) {
    RaceResults_RemoveInactiveWinPlayers(*(u32 *)gRaceResults);
}

#pragma thumb reset
