/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_PopFloat();

void ScriptVm_PopFloatThunk(void) {
    ScriptVm_PopFloat();
}

#pragma thumb reset
