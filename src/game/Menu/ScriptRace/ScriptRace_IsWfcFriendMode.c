/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRaceResults[];
s32 ScriptVariant_SetInt();

void ScriptRace_IsWfcFriendMode(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)gRaceResults + 0x34d));
}

#pragma thumb reset
