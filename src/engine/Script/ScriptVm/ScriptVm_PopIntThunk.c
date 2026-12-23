/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_PopInt();

void ScriptVm_PopIntThunk(void) {
    ScriptVm_PopInt();
}

#pragma thumb reset
