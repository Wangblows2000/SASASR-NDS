/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_ctor();
extern u8 ScriptThread_vtable[];

s32 ScriptThread_ctor(u8 *p0) {
    ScriptVm_ctor();
    *(u32 *)p0 = (u32)ScriptThread_vtable;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    return (s32)p0;
}

#pragma thumb reset
