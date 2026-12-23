/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 VMRefString_Release();
s32 ScriptTypeHandler_Find();

void ScriptVariant_Release(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x4) == 5) {
        VMRefString_Release((*(u32 *)p0 - 0x2));
        return;
    }
    s32 t0 = ScriptTypeHandler_Find();
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x14))(t0, *(u32 *)p0);
    }
}

#pragma thumb reset
