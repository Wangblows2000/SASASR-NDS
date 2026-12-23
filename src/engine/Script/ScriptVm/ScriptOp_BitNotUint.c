/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopUint();
s32 ScriptVm_PushInt();

void ScriptOp_BitNotUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint();
    ScriptVm_PushInt(p0, ~t0);
}

#pragma thumb reset
