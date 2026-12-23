/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt();
s32 ScriptOp_PopUint();
s32 _u32_div_f();
s32 ScriptVm_PushUint();

void ScriptOp_DivUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt();
    s32 t1 = ScriptOp_PopUint(p0);
    s32 t2 = _u32_div_f(t1, t0);
    ScriptVm_PushUint(p0, t2);
}

#pragma thumb reset
