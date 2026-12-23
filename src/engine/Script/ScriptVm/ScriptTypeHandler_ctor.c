/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 ScriptTypeHandler_vtable[];
s32 ScriptTypeHandler_Register();

s32 ScriptTypeHandler_ctor(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = (u32)ScriptTypeHandler_vtable;
    s32 t0 = ScriptTypeHandler_Register(p0, p2);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u8 *)((u8 *)p0 + 0x8) = 1;
    *(u32 *)((u8 *)p0 + 0xc) = p1;
    return (s32)p0;
}

#pragma thumb reset
