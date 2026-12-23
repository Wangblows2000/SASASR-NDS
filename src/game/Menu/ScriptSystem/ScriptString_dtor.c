/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 ScriptString_vtable[];
s32 ScriptHeap_Free();

s32 ScriptString_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptString_vtable;
    ScriptHeap_Free(*(u32 *)((u8 *)p0 + 0x8));
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    return (s32)p0;
}

#pragma thumb reset
