/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopFloat();
s32 _fadd();
s32 ScriptVm_PushFloat();

void ScriptOp_AddFloat(s32 p0) {
    s32 t0 = ScriptOp_PopFloat();
    s32 t1 = ScriptOp_PopFloat(p0);
    s32 t2 = _fadd(t1, t0);
    ScriptVm_PushFloat(p0, t2);
}

#pragma thumb reset
