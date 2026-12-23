/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt();
s32 ScriptOp_PopFloat();
s32 _ffix();
s32 ScriptVm_PushInt();

void ScriptOp_BitAndFloatInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt();
    ScriptOp_PopFloat(p0);
    s32 t1 = _ffix();
    ScriptVm_PushInt(p0, (t1 & t0));
}

#pragma thumb reset
