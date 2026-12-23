/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Entity_ctor();
extern u8 JumpLauncher_vtable[];

s32 JumpLauncher_Create(void) {
    s32 t0 = _Znwm(0x84);
    if (t0 != 0) {
        Entity_ctor();
        *(u32 *)t0 = (u32)JumpLauncher_vtable;
        *(u32 *)((u8 *)t0 + 0x50) = -1;
    }
    return t0;
}

#pragma thumb reset
