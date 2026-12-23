/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Entity_ctor();
extern u8 Projectile_vtable[];
s32 MinimapItem_ctor();

s32 Projectile_Create(void) {
    s32 t0 = _Znwm(0xe0);
    if (t0 != 0) {
        Entity_ctor();
        *(u32 *)t0 = (u32)Projectile_vtable;
        *(u32 *)((u8 *)t0 + 0x5c) = 0;
        *(u32 *)((u8 *)t0 + 0x60) = 0x1000;
        *(u32 *)((u8 *)t0 + 0x64) = 0;
        *(u8 *)(t0 + 0x68) = 1;
        MinimapItem_ctor((t0 + 0x70), 1);
    }
    return t0;
}

#pragma thumb reset
