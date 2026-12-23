/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptTypeHandler_Find();
s32 ScriptTypeHandler_GetName();
extern u8 kScriptTypeNames[];

s32 ScriptType_GetName(s32 p0) {
    s32 t0 = ScriptTypeHandler_Find();
    if (t0 != 0) {
        s32 t1 = ScriptTypeHandler_GetName();
        return t1;
    }
    return *(u32 *)((u8 *)kScriptTypeNames + ((s32)p0 << 2));
}

#pragma thumb reset
