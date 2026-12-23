/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopFloat();
s32 _ffix();
s32 ScriptVm_PushInt();

void ScriptOp_BitNotFloat(s32 p0) {
    ScriptOp_PopFloat();
    s32 t0 = _ffix();
    ScriptVm_PushInt(p0, ~t0);
}

#pragma thumb reset
