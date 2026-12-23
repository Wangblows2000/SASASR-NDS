/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt();
extern u8 kScriptNil[];
s32 ScriptVm_PushVariant();

void ScriptOp_Nil(s32 p0) {
    ScriptOp_PopInt();
    ScriptOp_PopInt(p0);
    ScriptVm_PushVariant(p0, kScriptNil);
}

#pragma thumb reset
