/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_Release();
s32 ScriptVariant_AddRef();

void ScriptVariant_Assign(u8 *p0, u8 *p1) {
    if ((s32)p0 != (s32)p1) {
        ScriptVariant_Release();
        *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
        *(u32 *)p0 = *(u32 *)p1;
        ScriptVariant_AddRef(p0);
    }
}

#pragma thumb reset
