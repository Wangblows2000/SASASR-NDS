/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 ScriptVariant_SetInt();

void Script_GetStringLength(s32 p0, u8 *p1) {
    s32 t0 = strlen(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
