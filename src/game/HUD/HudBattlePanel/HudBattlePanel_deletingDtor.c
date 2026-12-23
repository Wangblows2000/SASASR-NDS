/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 HudBattlePanel_vtable[];
s32 Sprite_Unload();
s32 _ZdlPv();

s32 HudBattlePanel_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudBattlePanel_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x24);
    if (t0 != 0) {
        if (t0 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        if (t1 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t2 != 0) {
        if (t2 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x4))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x4));
        }
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x18);
    if (t3 != 0) {
        Sprite_Unload(t3);
    }
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
