/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];

void ScriptRace_SetGrandPrixRace(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)*(u32 *)gGameData + 0xae0) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
}

#pragma thumb reset
