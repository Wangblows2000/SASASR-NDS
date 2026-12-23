// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudLapPosition.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudLapCounter.h"
#include "game/HUD/HudPositionCounter.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"

typedef struct Obj_0200aaf4_HudLapCounter_ctor Obj_0200aaf4_HudLapCounter_ctor;
typedef struct Obj_0200ae04_HudPositionCounter_ctor Obj_0200ae04_HudPositionCounter_ctor;
typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

struct Model_020098f0 {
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

struct Obj_020098f0_HudLapPosition_ctor {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    Model_020098f0 *f18;
    HudPositionCounter *f1c;
    HudPositionCounter *f20;
};

extern "C" {

}

#pragma thumb on

Obj_020098f0_HudLapPosition_ctor *HudLapPosition_ctor(Obj_020098f0_HudLapPosition_ctor *o, s32 a1, s32 a2, s32 a3, s32 p4, s32 p5, s32 p6, u8 *p7)
{
    char name[0x40];
    NameHash h;
    HudPositionCounter *part;
    Model_020098f0 *m;

    o->vt = HudLapPosition_vtable;
    o->f1c = 0;
    o->f18 = 0;
    o->f20 = 0;
    if (((s32 (*)(void *))NetManager_GetLinkType)((*(void * *)data_027e018c)) != 0) {
        p6 += 0x6000;
    }
    if (p7[0]) {
        part = (HudPositionCounter *)_Znwm(0x34);
        if (part != 0) {
            part = (HudPositionCounter *)HudPositionCounter_ctor((Obj_0200ae04_HudPositionCounter_ctor *)part, a1, (const char *)a2, (const char *)a3, 1, p5, p6);
        }
        o->f1c = part;
        part->screen = 0;
    }
    GetLocalizedSpriteName(a1, (s32)name);
    if (p7[0] && p7[1]) {
        h.hash = NameHash_FromString(&h, (const s8 *)name);
        m = (Model_020098f0 *)Sprite_Load(name, h, 1);
        o->f18 = m;
        m->f10 = p5;
        m->f14 = p6 + 0xc000;
        Sprite_SetCell((u8 *)o->f18, 2);
        o->f18->SetMode(2);
        o->f18->f24 = 0;
        p6 += 0x10000;
    }
    if (p7[1]) {
        part = (HudPositionCounter *)_Znwm(0x34);
        if (part != 0) {
            part = (HudPositionCounter *)HudLapCounter_ctor((Obj_0200aaf4_HudLapCounter_ctor *)part, a1, (const char *)a2, (const char *)a3, 0, p5, p6, p7[0]);
        }
        o->f20 = part;
        part->screen = 0;
    }
    o->f10 = p5;
    o->f14 = p6;
    o->f8 = 0;
    o->fc = 0;
    o->f7 = 0;
    return o;
}

s32 HudLapPosition_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudLapPosition_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x20);
    if (t0 != 0) {
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t1 != 0) {
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
    if (t2 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t2);
    }
    return (s32)p0;
}

s32 HudLapPosition_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudLapPosition_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x20);
    if (t0 != 0) {
        if (t0 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t1 != 0) {
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
    if (t2 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t2);
    }
    _ZdlPv(p0);
    return (s32)p0;
}

void HudLapPosition_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudLapPosition_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudLapPosition_unk_02009a6c(void) {
}

void HudLapPosition_unk_02009a70(void) {
}

void HudLapPosition_Update(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1c);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, p1, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x20);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x8))(t1, p1);
    }
}

void HudLapPosition_Draw(u8 *p0) {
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

void HudLapPosition_Show(u8 *p0) {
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

void HudLapPosition_Hide(u8 *p0) {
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

