/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];

void ScriptRace_AddTimeTrialRecord(void) {
    *(u8 *)((u8 *)*(u32 *)gGameData + 0xc04) = (*(u8 *)((u8 *)*(u32 *)gGameData + 0xc04) + 0x1);
}

#pragma thumb reset
