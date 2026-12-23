/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_PopIntThunk();

void ScriptOp_PopInt(void) {
    ScriptVm_PopIntThunk();
}

#pragma thumb reset
