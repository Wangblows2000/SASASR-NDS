/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_PopUintThunk();

void ScriptOp_PopUint(void) {
    ScriptVm_PopUintThunk();
}

#pragma thumb reset
