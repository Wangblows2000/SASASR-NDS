/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_SetUlong();

void Script_GetVBlankCount(s32 p0, s32 p1) {
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), *(u32 *)0x2fffc3c, *(u32 *)0x2fffc3c);
}

#pragma thumb reset
