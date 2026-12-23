/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt();
s32 ScriptVm_PushInt();

void ScriptOp_GreaterEqualInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt();
    s32 t1 = ScriptOp_PopInt(p0);
    s32 v2 = 1;
    if (t1 < t0) {
        v2 = 0;
    }
    ScriptVm_PushInt(p0, v2);
}

#pragma thumb reset
