/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 ScriptVariant_SetInt();

void Script_SetGhostTrack(s32 p0, u8 *p1) {
    *(u8 *)((u8 *)*(u32 *)gGameData + 0x1485) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
