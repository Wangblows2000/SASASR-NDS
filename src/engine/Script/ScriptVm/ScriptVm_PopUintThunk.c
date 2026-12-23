/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_PopUint();

void ScriptVm_PopUintThunk(void) {
    ScriptVm_PopUint();
}

#pragma thumb reset
