/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Entity_ctor();
extern u8 Firework_vtable[];

s32 Firework_Create(void) {
    s32 t0 = _Znwm(0x6c);
    if (t0 != 0) {
        Entity_ctor();
        *(u32 *)t0 = (u32)Firework_vtable;
    }
    return t0;
}

#pragma thumb reset
