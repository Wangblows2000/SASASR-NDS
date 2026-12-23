/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_PopString();

void ScriptOp_PopString(void) {
    ScriptVm_PopString();
}

#pragma thumb reset
