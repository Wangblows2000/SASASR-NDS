#include <nitro/types.h>
#include "game/HUD/HudEliminatorPanel.h"
#include "game/HUD/HudTimeLimit.h"

#pragma thumb on

s32 _Znwm();

s32 HudEliminatorPanel_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)HudEliminatorPanel_vtable;
    s32 t0 = _Znwm(0x24);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = (s32)HudTimeLimit_ctor((HudTimeLimit *)t0);
        v1 = t2;
    }
    *(u32 *)((u8 *)p0 + 0x18) = v1;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x7) = 0;
    return (s32)p0;
}

s32 HudEliminatorPanel_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudEliminatorPanel_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    return (s32)p0;
}

s32 _ZdlPv();

s32 HudEliminatorPanel_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudEliminatorPanel_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    _ZdlPv(p0);
    return (s32)p0;
}

void HudEliminatorPanel_Enter(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudEliminatorPanel_Exit(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudEliminatorPanel_unk_02009678(void) {
}

void HudEliminatorPanel_unk_0200967c(void) {
}

void HudEliminatorPanel_Update(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, p1, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    }
}

void HudEliminatorPanel_Draw(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
    }
}

void HudEliminatorPanel_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
        if (t0 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x20))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x20));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

void HudEliminatorPanel_Hide(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
        if (t0 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x24))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x24));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 0;
    }
}

void HudEliminatorPanel_OnMessage(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x28))(t0, p1, *(u32 *)((u8 *)*(u32 *)t0 + 0x28));
    }
}

void Sprite_SetFrame(void) {
}

#pragma thumb reset

