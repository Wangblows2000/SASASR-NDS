// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudRaceTimer.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/HudTimeDisplay.h"

typedef struct Obj_0200b87c_HudTimeDisplay_ctor Obj_0200b87c_HudTimeDisplay_ctor;
typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct Part_0200c470 Part_0200c470;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

struct Part_0200c470 {
    u8 pad0[6];
    u8 f6;
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

struct Model_0200c470 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void SetMode(s32);
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad18[0x24 - 0x18];
    s32 f24;
};

struct Obj_0200c470_HudRaceTimer_ctor {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    Model_0200c470 *f18;
    Part_0200c470 *f1c;
    Part_0200c470 *f20;
};

extern "C" {

}

#pragma thumb on

Obj_0200c470_HudRaceTimer_ctor *HudRaceTimer_ctor(Obj_0200c470_HudRaceTimer_ctor *o, const char *name, s32 a2, const char *a3, s32 a4, s32 x, s32 y)
{
    NameHash h;
    Model_0200c470 *m;
    Part_0200c470 *p;

    o->vt = HudRaceTimer_vtable;
    h.hash = NameHash_FromString(&h, (const s8 *)name);
    m = (Model_0200c470 *)Sprite_Load(name, h, 2);
    o->f18 = m;
    m->f10 = x;
    m->f14 = y;
    Sprite_SetCell((u8 *)o->f18, 0);
    o->f18->SetMode(0);
    o->f18->f24 = 0;
    p = (Part_0200c470 *)_Znwm(0x3c);
    if (p != 0) {
        p = (Part_0200c470 *)HudTimeDisplay_ctor((Obj_0200b87c_HudTimeDisplay_ctor *)p, a2, a3, 0, 0, x + 0x5000, y + 0x6000);
    }
    o->f1c = p;
    p->f6 = 1;
    p = (Part_0200c470 *)_Znwm(0x3c);
    if (p != 0) {
        p = (Part_0200c470 *)HudTimeDisplay_ctor((Obj_0200b87c_HudTimeDisplay_ctor *)p, a2, a3, 1, 2, x + 0x82000, y + 0x6000);
    }
    o->f20 = p;
    p->f6 = 1;
    o->f10 = x + 0x82000;
    o->f14 = y + 0x6000;
    o->f8 = 0;
    o->fc = 0;
    o->f7 = 0;
    return o;
}

s32 HudRaceTimer_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudRaceTimer_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
    if (t2 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t2);
    }
    return (s32)p0;
}

s32 HudRaceTimer_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudRaceTimer_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
    if (t2 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t2);
    }
    _ZdlPv(p0);
    return (s32)p0;
}

void HudRaceTimer_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudRaceTimer_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudRaceTimer_unk_0200c5b8(void) {
}

void HudRaceTimer_unk_0200c5bc(void) {
}

void HudRaceTimer_Update(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, p1, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x8))(t1, p1);
    }
}

void HudRaceTimer_Draw(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
    }
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
        if (t2 != 0) {
            Sprite_Draw((Obj_0203d2ec *)t2);
        }
    }
}

void HudRaceTimer_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x1c);
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x20))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x20));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x20);
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x20))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x20));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

void HudRaceTimer_Hide(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x1c);
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x24))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x24));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x20);
        if (t2 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x24))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x24));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 0;
    }
}

#pragma thumb reset

