/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopUint();
s32 ScriptOp_PopInt();
s32 ScriptVm_PushInt();

void ScriptOp_GreaterEqualIntUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint();
    s32 t1 = ScriptOp_PopInt(p0);
    s32 v2 = t1;
    if (t1 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)v2 < (u32)t0) {
        v3 = 0;
    }
    ScriptVm_PushInt(p0, v3);
}

#pragma thumb reset
