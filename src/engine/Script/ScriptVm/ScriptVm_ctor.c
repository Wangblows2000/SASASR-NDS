/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 ScriptVm_vtable[];

void ScriptVm_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptVm_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u16 *)((u8 *)p0 + 0x14) = 0;
    *(u16 *)((u8 *)p0 + 0x16) = 0;
    *(u16 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
}

#pragma thumb reset
