/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_ctor();
extern u8 Track_vtable[];
s32 __cxa_vec_new();

s32 Track_ctor(u8 *p0) {
    Entity_ctor();
    *(u32 *)p0 = (u32)Track_vtable;
    *(u32 *)((u8 *)p0 + 0x160) = 0;
    *(u32 *)((u8 *)p0 + 0x164) = 0x10;
    s32 t0 = __cxa_vec_new(*(u32 *)((u8 *)p0 + 0x164), 0x10, 0, 0, 0);
    *(u32 *)((u8 *)p0 + 0x168) = t0;
    *(u32 *)((u8 *)p0 + 0x18c) = 0xf;
    *(u32 *)((u8 *)p0 + 0x190) = 0;
    return (s32)p0;
}

#pragma thumb reset
