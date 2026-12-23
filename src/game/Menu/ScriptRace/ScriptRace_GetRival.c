/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Character_GetRival();
s32 ScriptVariant_SetInt();

void ScriptRace_GetRival(s32 p0, u8 *p1) {
    s32 t0 = Character_GetRival(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
