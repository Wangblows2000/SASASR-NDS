/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_ClearStack();
s32 ScriptVm_ReleaseGlobals();
s32 ScriptVm_AssignProgram();

void ScriptVm_ClearProgram(u8 *p0) {
    ScriptVm_ClearStack();
    if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
        ScriptVm_ReleaseGlobals(p0);
    }
    ScriptVm_AssignProgram(p0, 0);
}

#pragma thumb reset
