/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Entity_ctor();
extern u8 Debris_vtable[];

s32 Debris_Create(void) {
    s32 t0 = _Znwm(0x14c);
    if (t0 != 0) {
        Entity_ctor();
        *(u32 *)t0 = (u32)Debris_vtable;
        *(u32 *)((u8 *)t0 + 0x6c) = 0;
        *(u32 *)((u8 *)t0 + 0x70) = 0;
        *(u8 *)(t0 + 0x74) = 0;
        *(u32 *)(t0 + 0xc4) = 0;
    }
    return t0;
}

#pragma thumb reset
