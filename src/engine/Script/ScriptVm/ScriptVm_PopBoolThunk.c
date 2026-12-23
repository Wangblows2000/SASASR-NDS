/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_PopBool();

void ScriptVm_PopBoolThunk(void) {
    ScriptVm_PopBool();
}

#pragma thumb reset
