/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_ClearStack();
s32 ScriptVm_ReleaseGlobals();
s32 ScriptVm_AssignProgram();
s32 ScriptVm_AcquireGlobals();

void ScriptVm_SetProgram(u8 *p0, s32 p1) {
    ScriptVm_ClearStack();
    if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
        ScriptVm_ReleaseGlobals(p0);
    }
    ScriptVm_AssignProgram(p0, p1);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x8) + *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc));
    ScriptVm_AcquireGlobals(p0, t0);
}

#pragma thumb reset
