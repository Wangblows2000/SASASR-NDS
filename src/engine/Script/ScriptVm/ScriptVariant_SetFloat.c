/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_Release();

void ScriptVariant_SetFloat(u8 *p0, s32 p1) {
    ScriptVariant_Release();
    *(u32 *)((u8 *)p0 + 0x4) = 1;
    *(u32 *)p0 = p1;
}

#pragma thumb reset
