/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Entity_ctor();
extern u8 LevelProperties_vtable[];

s32 LevelProperties_Create(void) {
    s32 t0 = _Znwm(0x60);
    if (t0 != 0) {
        Entity_ctor();
        *(u32 *)t0 = (u32)LevelProperties_vtable;
    }
    return t0;
}

#pragma thumb reset
