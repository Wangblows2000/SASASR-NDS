/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopFloat();
s32 ScriptVm_PushFloat();

void ScriptOp_ToFloat(s32 p0) {
    s32 t0 = ScriptOp_PopFloat();
    ScriptVm_PushFloat(p0, t0);
}

#pragma thumb reset
