/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt();
s32 ScriptOp_PopUint();
s32 ScriptVm_PushUint();

void ScriptOp_AddUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt();
    s32 t1 = ScriptOp_PopUint(p0);
    ScriptVm_PushUint(p0, (t1 + t0));
}

#pragma thumb reset
