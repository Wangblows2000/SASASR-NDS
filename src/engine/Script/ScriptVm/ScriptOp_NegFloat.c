/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopFloat();
s32 _fsub();
s32 ScriptVm_PushFloat();

void ScriptOp_NegFloat(s32 p0) {
    s32 t0 = ScriptOp_PopFloat();
    s32 t1 = _fsub(0, t0);
    ScriptVm_PushFloat(p0, t1);
}

#pragma thumb reset
