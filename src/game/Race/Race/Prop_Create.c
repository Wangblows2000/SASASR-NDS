/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Entity_ctor();
extern u8 Prop_vtable[];

s32 Prop_Create(void) {
    s32 t0 = _Znwm(0x6c);
    if (t0 != 0) {
        Entity_ctor();
        *(u32 *)t0 = (u32)Prop_vtable;
        *(u32 *)((u8 *)t0 + 0x50) = -1;
        *(u32 *)((u8 *)t0 + 0x64) = 0;
        *(u32 *)((u8 *)t0 + 0x68) = 0;
    }
    return t0;
}

#pragma thumb reset
