// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudAimStars.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/Hud.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkG_0200a1d0 UnkG_0200a1d0;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

struct UnkG_0200a1d0 {
    u8 pad[0xbc4];
    u32 fbc4;
};

extern "C" void _ZdlPv(void *p);

struct Model_0200a080 {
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

struct Obj_0200a080_HudAimStars_ctor {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 f10;
    Model_0200a080 *f14;
    Model_0200a080 *f18[10];
    s32 f40;
    s32 f44;
    s32 f48;
};

#pragma thumb on

static inline void SetPos_0200a080(Model_0200a080 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

static inline void InitA(void *ov, s32 i) { Obj_0200a080_HudAimStars_ctor *o = (Obj_0200a080_HudAimStars_ctor *)ov; o->f18[i]->SetMode(0); }
static inline void Init2(void *ov, s32 i) { Obj_0200a080_HudAimStars_ctor *o = (Obj_0200a080_HudAimStars_ctor *)ov; SetPos_0200a080(o->f18[i], o->fc, o->f10); o->f18[i]->f24 = 0; }
Obj_0200a080_HudAimStars_ctor *HudAimStars_ctor(Obj_0200a080_HudAimStars_ctor *o, s32 a1, const char *name2, s32 mode, s32 p4, s32 p5)
{
    char name[0x40];
    NameHash h1;
    NameHash h2;
    Model_0200a080 *m;
    s32 i;

    o->vt = HudAimStars_vtable;
    o->fc = p4;
    o->f10 = p5;
    GetLocalizedSpriteName(a1, (s32)name);
    h1.hash = NameHash_FromString(&h1, (const s8 *)name);
    m = (Model_0200a080 *)Sprite_Load(name, h1, 2);
    o->f14 = m;
    SetPos_0200a080(m, o->fc, o->f10);
    Sprite_SetCell((u8 *)o->f14, mode);
    o->f14->SetMode(mode);
    o->f14->f24 = 0;
    o->fc += 0x30000;
    o->f10 += 0x6000;
    for (i = 0; i < 10; i++) {
        h2.hash = NameHash_FromString(&h2, (const s8 *)name2);
        o->f18[i] = (Model_0200a080 *)Sprite_Load(name2, h2, 2);
        Sprite_SetCell((u8 *)o->f18[i], 0);
        InitA(o, i);
        Init2(o, i);
    }
    o->f8 = -1;
    o->f7 = 0;
    o->f40 = 0;
    o->f44 = 0;
    o->f48 = 0;
    return o;
}

HudAimStars *HudAimStars_dtor(HudAimStars *s) {
    s32 i;
    s->vtable = HudAimStars_vtable;
    if (s->label != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)s->label);
    }
    for (i = 0; i < 10; i++) {
        if (s->stars[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)s->stars[i]);
        }
    }

    return s;
}

HudAimStars *HudAimStars_deletingDtor(HudAimStars *s) {
    s32 i;
    s->vtable = HudAimStars_vtable;
    if (s->label != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)s->label);
    }
    for (i = 0; i < 10; i++) {
        if (s->stars[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)s->stars[i]);
        }
    }
    _ZdlPv(s);
    return s;
}

void HudAimStars_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudAimStars_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudAimStars_unk_0200a1c8(void) {
}

void HudAimStars_unk_0200a1cc(void) {
}

void HudAimStars_Update(HudAimStars *o, u8 *p)
{
    s32 i;
    s32 x;
    Sprite *m;
    s32 j;
    s32 s;

    if (!o->isShown) {
        return;
    }
    if (o->shownStars == (u32)-1) {
        u32 n = (*(UnkG_0200a1d0 * *)&gGameData)->fbc4;
        for (i = 0; i < 10; i++) {
            if ((u32)i < n) {
                Sprite_SetCell((u8 *)o->stars[i], 2);
            } else {
                Sprite_SetCell((u8 *)o->stars[i], 0);
            }
        }
        o->shownStars = 0;
    }
    if (o->animState == 0) {
        u32 n = (*(UnkG_0200a1d0 * *)&gGameData)->fbc4;
        u32 tgt = *(u32 *)(p + 0x7e0);
        u32 cur = o->shownStars;
        if (cur != tgt) {
            o->animPhase = 0;
            if (tgt > cur) {
                o->animStar = cur;
                o->animState = 1;
                Sprite_SetCell((u8 *)o->stars[cur], 1);
                o->shownStars++;
            } else {
                cur--;
                o->shownStars = cur;
                o->animStar = cur;
                if (cur < n) {
                    Sprite_SetCell((u8 *)o->stars[cur], 2);
                } else {
                    Sprite_SetCell((u8 *)o->stars[cur], 0);
                }
                o->animState = 1;
            }
        }
    }
    if (o->animState != 0) {
        if (o->animState == 2) {
            o->animPhase += 0x800;
        } else {
            o->animPhase += 0x1000;
        }
        s = FX_SinCosTable_[(*(volatile s32 *)&o->animPhase >> 4) * 2] + 0x1000;
        m = o->stars[o->animStar];
        m->scaleX = s;
        m->scaleY = s;
        if (o->animPhase >= 0x8000) {
            o->animState = 0;
        }
    }
    {
    s32 xx;
    xx = o->x;
    for (j = 0; j < 10; j++) {
        s32 y = o->y;
        m = o->stars[j];
        m->x = xx;
        m->y = y;
        xx += 0xe000;
    }
    }
}

void HudAimStars_Draw(HudAimStars *s) {
    s32 i;
    if (s->isShown) {
        for (i = 0; i < 10; i++) {
            Sprite_Draw((Obj_0203d2ec *)s->stars[i]);
        }
        if (s->label != NULL) {
            Sprite_Draw((Obj_0203d2ec *)s->label);
        }
    }
}
#pragma thumb reset

struct UnkObj_0200a308 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200a308_HudAimStars_Show {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x14 - 8];
    UnkObj_0200a308 *f14;
    UnkObj_0200a308 *arr[10];
};

#pragma thumb on
extern "C" void HudAimStars_Show(UnkStruct_0200a308_HudAimStars_Show *s) {
    s32 i;
    if (!s->f7) {
        if (s->f14 != NULL) {
            s->f14->f2();
        }
        for (i = 0; i < 10; i++) {
            s->arr[i]->f2();
        }
        s->f7 = 1;
    }
}
#pragma thumb reset

struct UnkObj_0200a338 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200a338_HudAimStars_Hide {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x14 - 8];
    UnkObj_0200a338 *f14;
    UnkObj_0200a338 *arr[10];
};

#pragma thumb on
extern "C" void HudAimStars_Hide(UnkStruct_0200a338_HudAimStars_Hide *s) {
    s32 i;
    if (s->f7) {
        if (s->f14 != NULL) {
            s->f14->f3();
        }
        for (i = 0; i < 10; i++) {
            s->arr[i]->f3();
        }
        s->f7 = 0;
    }
}
#pragma thumb reset

