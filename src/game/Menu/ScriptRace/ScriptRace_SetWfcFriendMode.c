/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRaceResults[];

void ScriptRace_SetWfcFriendMode(s32 p0, u8 *p1) {
    s32 v0 = 1;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
        v0 = 0;
    }
    *(u8 *)((u8 *)*(u32 *)gRaceResults + 0x34d) = v0;
}

#pragma thumb reset
