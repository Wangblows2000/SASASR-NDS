/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 Entity_vtable[];
s32 _ZdlPv();

s32 Entity_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Entity_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
