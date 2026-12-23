/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopBool();
s32 ScriptVm_PushInt();

void ScriptOp_Not(s32 p0) {
    s32 t0 = ScriptOp_PopBool();
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    ScriptVm_PushInt(p0, v1);
}

#pragma thumb reset
