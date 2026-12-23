/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_Release();
s32 VMRefString_AddRef();

void ScriptVariant_SetRefString(u8 *p0, s32 p1) {
    ScriptVariant_Release();
    *(u32 *)((u8 *)p0 + 0x4) = 5;
    *(u32 *)p0 = (u32)((u8 *)p1 + 0x2);
    VMRefString_AddRef(p1);
}

#pragma thumb reset
