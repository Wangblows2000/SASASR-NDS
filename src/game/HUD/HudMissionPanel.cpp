// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudMissionPanel.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/HudAimStars.h"
#ifdef PLATFORM_DC
#include "game/HUD/Hud.h"
#endif
#include "game/HUD/HudTimeLimit.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

struct UnkObj_020096ec {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(s32 a);
    u8 pad4[0x10 - 4];
    s32 f10;
    s32 f14;
    u8 pad18[0x24 - 0x18];
    s32 f24;
};

struct UnkStruct_020096ec_HudMissionPanel_ctor {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u32 f8;
    u32 fc;
    UnkObj_020096ec *f10;
    void *f14;
    HudAimStars *f18;
};

extern "C" {
}

#pragma thumb on
extern "C" UnkStruct_020096ec_HudMissionPanel_ctor *HudMissionPanel_ctor(UnkStruct_020096ec_HudMissionPanel_ctor *s, s32 a1, s32 a2, s32 a3, s32 x, s32 y) {
    NameHash v;
    void *p;
    UnkObj_020096ec *o;
    s->vt = HudMissionPanel_vtable;
#ifdef PLATFORM_DC
    a1 = (s32)data_02103374;    /* the closed frame of the race times, at its place (gfx2d_layout.c) */
#endif
    v.hash = NameHash_FromString(&v, (const s8 *)a1);
    o = ((UnkObj_020096ec * (*)(s32, NameHash, s32))Sprite_Load)(a1, v, 2);
    s->f10 = o;
    o->f10 = x;
    o->f14 = y;
#ifdef PLATFORM_DC
    o->f10 = 0x2000;
#endif
    Sprite_SetCell((u8 *)s->f10, 0);
    s->f10->f6(0);
    s->f10->f24 = 0;
    p = _Znwm(0x4c);
    if (p != NULL) {
        p = ((HudAimStars * (*)(void *, s32, void *, s32, s32, s32))HudAimStars_ctor)(p, a2, data_02103550, 2, x + 0x6000, y + 0x5000);
    }
    s->f18 = (HudAimStars *)p;
    s->f18->screen = 1;
    p = _Znwm(0x24);
    if (p != NULL) {
        p = ((void * (*)(void *))HudTimeLimit_ctor)(p);
    }
    s->f14 = p;
    s->f8 = 0;
    s->fc = 0;
    s->f7 = 0;
    return s;
}

s32 HudMissionPanel_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudMissionPanel_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x10);
    if (t2 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t2);
    }
    return (s32)p0;
}

s32 HudMissionPanel_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudMissionPanel_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x10);
    if (t2 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t2);
    }
    _ZdlPv(p0);
    return (s32)p0;
}

void HudMissionPanel_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudMissionPanel_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudMissionPanel_unk_02009808(void) {
}

void HudMissionPanel_unk_0200980c(void) {
}

void HudMissionPanel_Update(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, p1, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x8))(t1, p1);
    }
}

void HudMissionPanel_Draw(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x14);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
    }
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t2 = *(u32 *)((u8 *)p0 + 0x10);
        if (t2 != 0) {
            Sprite_Draw((Obj_0203d2ec *)t2);
        }
    }
}

void HudMissionPanel_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x14);
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x20))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x20));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x20))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x20));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

void HudMissionPanel_Hide(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x14);
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x24))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x24));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x24))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x24));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 0;
    }
}

void HudMissionPanel_OnMessage(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x28))(t0, p1, *(u32 *)((u8 *)*(u32 *)t0 + 0x28));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x28))(t1, p1);
    }
}

#pragma thumb reset

