// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudLapCounter.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/Hud.h"
#include "game/Race/GameMode.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);

struct Model_0200aaf4 {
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

struct Obj_0200aaf4_HudLapCounter_ctor {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u8 f8;
    u8 pad9[3];
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    Model_0200aaf4 *f24;
    Model_0200aaf4 *f28;
    Model_0200aaf4 *f2c;
    Model_0200aaf4 *f30;
};

static inline void SetPos_0200aaf4(Model_0200aaf4 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

#pragma thumb on

Obj_0200aaf4_HudLapCounter_ctor *HudLapCounter_ctor(Obj_0200aaf4_HudLapCounter_ctor *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y, u8 flag)
{
    char name[0x40];
    NameHash h1;
    NameHash h2;
    NameHash h3;
    NameHash h4;
    Model_0200aaf4 *m;

    o->vt = HudLapCounter_vtable;
    o->f7 = flag;
    GetLocalizedSpriteName(a1, (s32)name);
    h1.hash = NameHash_FromString(&h1, (const s8 *)name);
    m = (Model_0200aaf4 *)Sprite_Load(name, h1, 1);
    o->f24 = m;
    m->f10 = x;
    m->f14 = y;
    Sprite_SetCell((u8 *)o->f24, mode);
    o->f24->SetMode(mode);
    o->f24->f24 = 0;
    if (o->f7) {
        y += 0x1000;
    } else {
        y -= 0x8000;
    }
    o->f14 = x + 0x18000;
    h2.hash = NameHash_FromString(&h2, (const s8 *)n2);
    m = (Model_0200aaf4 *)Sprite_Load(n2, h2, 1);
    o->f28 = m;
    Sprite_SetCell((u8 *)m, 0);
    o->f28->SetMode(0);
    SetPos_0200aaf4(o->f28, x + 0x18000, y);
    o->f28->f24 = 0;
    if (!o->f7) {
        y += 0x7000;
    }
    o->f18 = x + 0x2c000;
    h3.hash = NameHash_FromString(&h3, (const s8 *)n3);
    m = (Model_0200aaf4 *)Sprite_Load(n3, h3, 1);
    o->f2c = m;
    Sprite_SetCell((u8 *)m, 10);
    o->f2c->SetMode(10);
    SetPos_0200aaf4(o->f2c, x + 0x2c000, y);
    o->f2c->f24 = 0;
    h4.hash = NameHash_FromString(&h4, (const s8 *)n3);
    m = (Model_0200aaf4 *)Sprite_Load(n3, h4, 1);
    o->f30 = m;
    Sprite_SetCell((u8 *)m, 0);
    o->f30->SetMode(0);
    SetPos_0200aaf4(o->f30, x + 0x2c000, y);
    o->f30->f24 = 0;
    o->f1c = x + 0x2c000;
    o->f20 = y;
    o->fc = 0;
    o->f10 = 0;
    o->f8 = 0;
    return o;
}

UnkStruct_0200ac34 *HudLapCounter_dtor(UnkStruct_0200ac34 *s) {
    s32 i;
    s->vt = HudLapCounter_vtable;
    if (s->f24 != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)s->f24);
    }
    for (i = 0; i < 3; i++) {
        if (s->objs[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)s->objs[i]);
        }
    }

    return s;
}

UnkStruct_0200ac64 *HudLapCounter_deletingDtor(UnkStruct_0200ac64 *s) {
    s32 i;
    s->vt = HudLapCounter_vtable;
    if (s->f24 != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)s->f24);
    }
    for (i = 0; i < 3; i++) {
        if (s->objs[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)s->objs[i]);
        }
    }
    _ZdlPv(s);
    return s;
}

void HudLapCounter_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudLapCounter_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudLapCounter_unk_0200acb4(void) {
}

void HudLapCounter_unk_0200acb8(void) {
}

#pragma thumb reset

struct UnkObj_0200acbc {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 a);
    u8 pad4[0x28 - 4];
    u8 f28;
};

struct UnkStruct_0200acbc_HudLapCounter_Update {
    u8 pad[8];
    u8 f8;
    u8 pad9[0xc - 9];
    u32 fc;
    u32 f10;
    u8 pad14[0x28 - 0x14];
    UnkObj_0200acbc *objs[3];
};

#pragma thumb on
extern "C" void HudLapCounter_Update(UnkStruct_0200acbc_HudLapCounter_Update *s, u8 *p) {
    s->fc = *(u32 *)(p + 0xac0) + 1;
    s->f10 = *(u32 *)((*(u8 * *)&gGameData) + 0xb10);
    if (s->f10 != 0 && s->fc > s->f10) {
        s->fc = s->f10;
    }
    if (s->fc > 6) {
        s->fc = 6;
    }
    if (s->f8) {
        Sprite_SetCell((u8 *)s->objs[0], s->fc);
        s->objs[0]->f6(s->fc);
        Sprite_SetCell((u8 *)s->objs[2], s->f10);
        s->objs[2]->f6(s->f10);
        if (s->f10 == 0) {
            s->objs[1]->f28 = 0;
            s->objs[2]->f28 = 0;
        } else {
            s->objs[1]->f28 = 1;
            s->objs[2]->f28 = 1;
        }
        HudLapCounter_LayoutDigits((UnkStruct_0200ad60 *)s);
    }
}

void HudLapCounter_Draw(UnkStruct_0200ad38 *s) {
    s32 i;
    if (s->f8) {
        if (s->f24 != NULL) {
            Sprite_Draw((Obj_0203d2ec *)s->f24);
        }
        for (i = 0; i < 3; i++) {
            Sprite_Draw((Obj_0203d2ec *)s->objs[i]);
        }
    }
}
#pragma thumb reset

static inline void SetXY(Sprite *o, s32 x, s32 y) {
    o->x = x;
    o->y = y;
}

#pragma thumb on
void HudLapCounter_LayoutDigits(UnkStruct_0200ad60 *s) {
    s32 y = s->f20;
    s32 x;
    s32 i;
    if (!s->f7) {
        y -= 0xa000;
    }
    SetXY(s->objs[0], s->f14, y);
    x = s->f1c;
    for (i = 1; i < 3; i++) {
        SetXY(s->objs[i], x, s->f20);
        x += kLapCounterGlyphWidths[s->objs[i]->cellIndex] << 12;
    }
}
#pragma thumb reset

struct UnkObj_0200ada4 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200ada4_HudLapCounter_Show {
    u8 pad[8];
    u8 f8;
    u8 pad9[0x24 - 9];
    UnkObj_0200ada4 *f24;
    UnkObj_0200ada4 *objs[3];
};

#pragma thumb on
extern "C" void HudLapCounter_Show(UnkStruct_0200ada4_HudLapCounter_Show *s) {
    s32 i;
    if (!s->f8) {
        if (s->f24 != NULL) {
            s->f24->f2();
        }
        for (i = 0; i < 3; i++) {
            s->objs[i]->f2();
        }
        s->f8 = 1;
    }
}
#pragma thumb reset

struct UnkObj_0200add4 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200add4_HudLapCounter_Hide {
    u8 pad[8];
    u8 f8;
    u8 pad9[0x24 - 9];
    UnkObj_0200add4 *f24;
    UnkObj_0200add4 *objs[3];
};

#pragma thumb on
extern "C" void HudLapCounter_Hide(UnkStruct_0200add4_HudLapCounter_Hide *s) {
    s32 i;
    if (s->f8) {
        if (s->f24 != NULL) {
            s->f24->f3();
        }
        for (i = 0; i < 3; i++) {
            s->objs[i]->f3();
        }
        s->f8 = 0;
    }
}
#pragma thumb reset

