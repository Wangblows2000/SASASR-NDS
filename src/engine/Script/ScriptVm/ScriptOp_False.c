/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt();
s32 ScriptVm_PushInt();

void ScriptOp_False(s32 p0) {
    ScriptOp_PopInt();
    ScriptOp_PopInt(p0);
    ScriptVm_PushInt(p0, 0);
}

#pragma thumb reset
