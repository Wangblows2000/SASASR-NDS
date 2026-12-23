// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudBattlePanel.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/HudBattleHealth.h"
#include "game/HUD/HudTimeLimit.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma thumb on

/* Constructor (called from Hud_AddElement). f18/f1c are cleared before x/y are set. */
HudBattlePanel *HudBattlePanel_ctor(HudBattlePanel *o, const char *a, const char *b, const char *c, const char *d, s32 e, s32 x, s32 y) {
    void *p;
    o->vtable = HudBattlePanel_vtable;
    o->unk_18 = 0;
    o->unk_1c = 0;
    o->x = x + 0x6000;
    o->y = y + 0x1d000;
    o->unk_8 = 0;
    o->unk_c = 0;
    o->isShown = 0;
    p = _Znwm(0x64);
    if (p != NULL) {
        p = HudBattleHealth_ctor((HudBattleHealth *)p);
    }
    o->health = (HudBattleHealth *)p;
    p = _Znwm(0x24);
    if (p != NULL) {
        p = HudTimeLimit_ctor((HudTimeLimit *)p);
    }
    o->timeLimit = (HudTimeLimit *)p;
    return o;
}

s32 HudBattlePanel_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudBattlePanel_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x24);
    if (t0 != 0) {
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t2 != 0) {
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x4))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x4));
        }
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x18);
    if (t3 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t3);
    }
    return (s32)p0;
}

s32 HudBattlePanel_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudBattlePanel_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x24);
    if (t0 != 0) {
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t2 != 0) {
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x4))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x4));
        }
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x18);
    if (t3 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t3);
    }
    _ZdlPv(p0);
    return (s32)p0;
}

void HudBattlePanel_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudBattlePanel_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudBattlePanel_unk_020094fc(void) {
}

void HudBattlePanel_unk_02009500(void) {
}

#pragma thumb reset

struct UnkObj_02009504 {
    virtual void f0();
    virtual void f1();
    virtual void f2(s32 a);
};

struct UnkStruct_02009504_HudBattlePanel_Update {
    u8 pad[0x1c];
    UnkObj_02009504 *f1c;
    UnkObj_02009504 *f20;
    UnkObj_02009504 *f24;
};

#pragma thumb on
extern "C" void HudBattlePanel_Update(UnkStruct_02009504_HudBattlePanel_Update *s, s32 a) {
    if (s->f1c != NULL) {
        s->f1c->f2(a);
    }
    if (s->f24 != NULL) {
        s->f24->f2(a);
    }
    s->f20->f2(a);
}

void HudBattlePanel_Draw(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x24);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
    }
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0xc))(*(u32 *)((u8 *)p0 + 0x20), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0xc));
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
        if (t2 != 0) {
            Sprite_Draw((Obj_0203d2ec *)t2);
        }
    }
}

void HudBattlePanel_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x1c);
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x20))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x20));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x24);
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x20))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x20));
        }
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0x20))(*(u32 *)((u8 *)p0 + 0x20), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0x20));
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

void HudBattlePanel_Hide(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x24);
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x24))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x24));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x1c);
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x24))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x24));
        }
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0x24))(*(u32 *)((u8 *)p0 + 0x20), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0x24));
        *(u8 *)((u8 *)p0 + 0x7) = 0;
    }
}

void HudBattlePanel_OnMessage(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x24);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x28))(t0, p1, *(u32 *)((u8 *)*(u32 *)t0 + 0x28));
    }
}

void HudElement_unk_020095f0(void) {
}

void HudElement_Exit(void) {
}

#pragma thumb reset

