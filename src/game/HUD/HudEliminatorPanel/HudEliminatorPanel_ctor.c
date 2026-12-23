/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 HudEliminatorPanel_vtable[];
s32 _Znwm();
s32 HudTimeLimit_ctor();

s32 HudEliminatorPanel_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)HudEliminatorPanel_vtable;
    s32 t0 = _Znwm(0x24);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = HudTimeLimit_ctor();
        v1 = t2;
    }
    *(u32 *)((u8 *)p0 + 0x18) = v1;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x7) = 0;
    return (s32)p0;
}

#pragma thumb reset
