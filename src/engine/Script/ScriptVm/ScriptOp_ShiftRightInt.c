/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt();
s32 ScriptVm_PushInt();

void ScriptOp_ShiftRightInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt();
    s32 t1 = ScriptOp_PopInt(p0);
    if (t0 >= 0) {
        ScriptVm_PushInt(p0, ((s32)t1 >> t0));
        return;
    }
    ScriptVm_PushInt(p0, (t1 << t0));
}

#pragma thumb reset
