/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 ScriptVm_vtable[];
s32 ScriptVm_ClearProgram();
s32 _ZdlPv();

s32 ScriptVm_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptVm_vtable;
    ScriptVm_ClearProgram(p0, ScriptVm_vtable);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
