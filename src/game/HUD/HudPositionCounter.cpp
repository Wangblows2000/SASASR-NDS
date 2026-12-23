// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudPositionCounter.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/Hud.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;
typedef struct UnkStruct_0200afb0_Cfg UnkStruct_0200afb0_Cfg;

struct UnkStruct_0200afb0_Cfg {
    u8 unk0[0xa];
    u8 unkA;
};

extern "C" void _ZdlPv(void *p);

struct Model_0200ae04 {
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

struct Obj_0200ae04_HudPositionCounter_ctor {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    Model_0200ae04 *f24;
    Model_0200ae04 *f28;
    Model_0200ae04 *f2c;
    Model_0200ae04 *f30;
};

static inline void SetPos_0200ae04(Model_0200ae04 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

#pragma thumb on

Obj_0200ae04_HudPositionCounter_ctor *HudPositionCounter_ctor(Obj_0200ae04_HudPositionCounter_ctor *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y)
{
    char name[0x40];
    NameHash h1;
    NameHash h2;
    NameHash h3;
    NameHash h4;
    Model_0200ae04 *m;

    o->vt = HudPositionCounter_vtable;
    GetLocalizedSpriteName(a1, (s32)name);
    h1.hash = NameHash_FromString(&h1, (const s8 *)name);
    m = (Model_0200ae04 *)Sprite_Load(name, h1, 1);
    o->f24 = m;
    m->f10 = x;
    m->f14 = y;
    Sprite_SetCell((u8 *)o->f24, mode);
    o->f24->SetMode(mode);
    o->f24->f24 = 0;
    o->f1c = x + 0x18000;
    h2.hash = NameHash_FromString(&h2, (const s8 *)n2);
    m = (Model_0200ae04 *)Sprite_Load(n2, h2, 1);
    o->f28 = m;
    m->SetMode(0);
    SetPos_0200ae04(o->f28, x + 0x18000, y - 0x8000);
    o->f28->f24 = 0;
    x += 0x2c000;
    o->f20 = x;
    h3.hash = NameHash_FromString(&h3, (const s8 *)n3);
    m = (Model_0200ae04 *)Sprite_Load(n3, h3, 1);
    o->f2c = m;
    m->SetMode(10);
    Sprite_SetCell((u8 *)o->f2c, 10);
    SetPos_0200ae04(o->f2c, x, y - 0x1000);
    o->f2c->f24 = 0;
    x += kPositionCounterGlyphWidths[0xa] << 12;
    h4.hash = NameHash_FromString(&h4, (const s8 *)n3);
    m = (Model_0200ae04 *)Sprite_Load(n3, h4, 1);
    o->f30 = m;
    m->SetMode(0);
    Sprite_SetCell((u8 *)o->f30, 0);
    SetPos_0200ae04(o->f30, x, y - 0x1000);
    o->f30->f24 = 0;
    o->f14 = x;
    o->f18 = y - 0x1000;
    o->f8 = 0;
    o->fc = 0;
    o->f10 = 0;
    o->f7 = 0;
    return o;
}

UnkStruct_0200af28 *HudPositionCounter_dtor(UnkStruct_0200af28 *s) {
    s32 i;
    s->vt = HudPositionCounter_vtable;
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

UnkStruct_0200af58 *HudPositionCounter_deletingDtor(UnkStruct_0200af58 *s) {
    s32 i;
    s->vt = HudPositionCounter_vtable;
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

void HudPositionCounter_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudPositionCounter_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudPositionCounter_unk_0200afa8(void) {
}

void HudPositionCounter_unk_0200afac(void) {
}

struct UnkStruct_0200afb0_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 n);
    u8 unk4[0xc];
    fx32 x;
    fx32 y;
};

struct UnkStruct_0200afb0_HudPositionCounter_Update {
    u8 unk0[7];
    u8 unk7;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u8 unk14[4];
    fx32 unk18;
    fx32 unk1C;
    fx32 unk20;
    u8 unk24[4];
    UnkStruct_0200afb0_Obj *obj28;
    UnkStruct_0200afb0_Obj *obj2C;
    UnkStruct_0200afb0_Obj *obj30;
};

static inline void SetPos_0200afb0(UnkStruct_0200afb0_Obj *o, fx32 x, fx32 y) {
    o->x = x;
    o->y = y;
}

extern "C" void HudPositionCounter_Update(UnkStruct_0200afb0_HudPositionCounter_Update *s, UnkStruct_0200afb0_Arg *p) {
    fx32 x;
    s32 mode;
    Race *g;
    s->unk8 = p->unkB58;
    g = gRace;
    mode = g->modeId;
    if (mode == 13 || mode == 14 || mode == 3 || mode == 10) {
        if (p->unkACC != 0) {
            s->unkC = s->unk10;
        } else {
            u32 v = Race_CountNotEliminated(g);
            s->unkC = v;
            s->unk10 = v;
        }
    } else {
        s->unkC = g->racerCount;
    }
    if (s->unkC != 0 && s->unk8 > s->unkC) {
        s->unk8 = s->unkC;
    }
    if (s->unk8 > 6) {
        s->unk8 = 6;
    }
    if (s->unk7 != 0) {
        s->obj28->f6(s->unk8);
        Sprite_SetCell((u8 *)s->obj28, s->unk8);
        s->obj30->f6(s->unkC);
        Sprite_SetCell((u8 *)s->obj30, s->unkC);
        SetPos_0200afb0(s->obj28, s->unk1C, s->unk18 - 0xa000);
        x = s->unk20;
        SetPos_0200afb0(s->obj2C, x, s->unk18);
        x += (*(UnkStruct_0200afb0_Cfg *)kPositionCounterGlyphWidths).unkA << 12;
        SetPos_0200afb0(s->obj30, x, s->unk18);
    }
}

void HudPositionCounter_Draw(UnkStruct_0200b070 *s) {
    s32 i;
    if (s->f7) {
        if (s->f24 != NULL) {
            Sprite_Draw((Obj_0203d2ec *)s->f24);
        }
        for (i = 0; i < 3; i++) {
            Sprite_Draw((Obj_0203d2ec *)s->objs[i]);
        }
    }
}
#pragma thumb reset

struct UnkObj_0200b098 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200b098_HudPositionCounter_Show {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x24 - 8];
    UnkObj_0200b098 *f24;
    UnkObj_0200b098 *objs[3];
};

#pragma thumb on
extern "C" void HudPositionCounter_Show(UnkStruct_0200b098_HudPositionCounter_Show *s) {
    s32 i;
    if (!s->f7) {
        if (s->f24 != NULL) {
            s->f24->f2();
        }
        for (i = 0; i < 3; i++) {
            s->objs[i]->f2();
        }
        s->f7 = 1;
    }
}
#pragma thumb reset

struct UnkObj_0200b0c8 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200b0c8_HudPositionCounter_Hide {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x24 - 8];
    UnkObj_0200b0c8 *f24;
    UnkObj_0200b0c8 *objs[3];
};

#pragma thumb on
extern "C" void HudPositionCounter_Hide(UnkStruct_0200b0c8_HudPositionCounter_Hide *s) {
    s32 i;
    if (s->f7) {
        if (s->f24 != NULL) {
            s->f24->f3();
        }
        for (i = 0; i < 3; i++) {
            s->objs[i]->f3();
        }
        s->f7 = 0;
    }
}
#pragma thumb reset

