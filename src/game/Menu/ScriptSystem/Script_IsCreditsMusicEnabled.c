/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCreditsMusicEnabled[];
s32 ScriptVariant_SetInt();

void Script_IsCreditsMusicEnabled(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)sCreditsMusicEnabled);
}

#pragma thumb reset
