// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudBoostLines.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/Items/Pickup.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_atanidx.h"
#include "libs/NitroSDK/gx/gx_g2.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkEntry_0200a724 UnkEntry_0200a724;
typedef struct UnkGlobal_0200a724 UnkGlobal_0200a724;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

struct UnkEntry_0200a724 {
    u8 pad[0x18];
    s32 f18;
    u8 pad1c[0x28 - 0x1c];
};

struct UnkGlobal_0200a724 {
    s32 index;
    u8 pad4[8];
    UnkEntry_0200a724 *entries;
};

extern "C" void _ZdlPv(void *p);

static inline void SetXY(Sprite *o, s32 x, s32 y) {
    o->x = x;
    o->y = y;
}

static inline void Init2(void *sv, s32 i) { HudBoostLines *s = (HudBoostLines *)sv; SetXY(s->lines[i], 0, 0); s->lines[i]->priority = 1; s->lines[i]->isTranslucent = 1; }
#pragma thumb on
HudBoostLines *HudBoostLines_ctor(HudBoostLines *s, s32 a1) {
    s32 i;
    NameHash v;
    s32 t;
    s->vtable = HudBoostLines_vtable;
    for (i = 0; i < 4; i++) {
        v.hash = NameHash_FromString(&v, (const s8 *)a1);
        s->lines[i] = ((Sprite * (*)(s32, NameHash, s32))Sprite_Load)(a1, v, 1);
        Sprite_SetCell((u8 *)s->lines[i], 0);
        Init2(s, i);
    }
    s->isShown = 0;
    s->isActive = 0;
    s->opacity = 0;
    s->maxOpacity = 0xc000;
    t = (*(UnkGlobal_0200a724 * *)&gTrackTable)->entries[(*(UnkGlobal_0200a724 * *)&gTrackTable)->index].f18;
    if (t == 4 || t == 6 || t == 10) {
        s->maxOpacity = 0x6000;
    }
    return s;
}
#pragma thumb reset

#define REG_BLDCNT (*(vu16 *)DSREG(0x04000050))

#pragma thumb on
HudBoostLines *HudBoostLines_dtor(HudBoostLines *s) {
    s32 i;
    s->vtable = HudBoostLines_vtable;
    for (i = 0; i < 4; i++) {
        if (s->lines[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)s->lines[i]);
        }
    }
    REG_BLDCNT = 0;

    return s;
}

HudBoostLines *HudBoostLines_deletingDtor(HudBoostLines *s) {
    s32 i;
    s->vtable = HudBoostLines_vtable;
    for (i = 0; i < 4; i++) {
        if (s->lines[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)s->lines[i]);
        }
    }
    REG_BLDCNT = 0;
    _ZdlPv(s);
    return s;
}

void HudBoostLines_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudBoostLines_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudBoostLines_unk_0200a834(void) {
}

void HudBoostLines_unk_0200a838(void) {
}

#pragma thumb reset

struct Part_0200a83c {
    virtual void v0();
    virtual void v1();
    virtual void Show();
    virtual void Hide();
};

struct Obj_0200a83c_HudBoostLines_Update {
    u8 pad0[7];
    u8 f7;
    u8 f8;
    u8 pad9[0x2c - 9];
    Part_0200a83c *parts[4];
    s32 f3c;
    s32 f40;
};

static inline BOOL IsMode_0200a83c(u8 *p)
{
    BOOL r = TRUE;
    s32 m = *(s32 *)(p + 0x814);
    if (m != 2 && m != 1) {
        r = FALSE;
    }
    return r;
}

#pragma thumb on

void HudBoostLines_Update(Obj_0200a83c_HudBoostLines_Update *o, u8 *p)
{
    s32 i;

    if ((IsMode_0200a83c(p) || *(s32 *)(p + 0x938) == 0x14) && Racer_IsCameraTarget((s32)p) &&
        gRace->cameras->currentId == 0 && *(s32 *)(p + 0x964) <= 0) {
        if (!o->f8) {
            HudBoostLines_Randomize((HudBoostLines *)o);
            for (i = 0; i < 4; i++) {
                if (o->parts[i] != 0) {
                    o->parts[i]->Show();
                }
            }
            o->f7 = 1;
            o->f8 = 1;
        }
        if (o->f3c < o->f40) {
            o->f3c += 0x1000;
        }
    } else if (o->f3c >= 0x1000 && *(s32 *)(p + 0x964) <= 0) {
        o->f3c -= 0x1000;
    } else if (o->f8) {
        for (i = 0; i < 4; i++) {
            if (o->parts[i] != 0) {
                o->parts[i]->Hide();
            }
        }
        o->f7 = 0;
        o->f8 = 0;
        o->f3c = 0;
    }
    if (o->f8) {
        HudBoostLines_Randomize((HudBoostLines *)o);
    }
}

void HudBoostLines_Draw(HudBoostLines *s) {
    s32 i;
    if (s->isShown) {
        for (i = 0; i < 4; i++) {
            if (s->lines[i] != NULL) {
                Sprite_Draw((Obj_0203d2ec *)s->lines[i]);
            }
        }
    }
}
#pragma thumb reset

struct UnkObj_0200a934 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200a934_HudBoostLines_Show {
    u8 pad[7];
    u8 f7;
    u8 f8;
    u8 pad9[0x2c - 9];
    UnkObj_0200a934 *objs[4];
};

#pragma thumb on
extern "C" void HudBoostLines_Show(UnkStruct_0200a934_HudBoostLines_Show *s) {
    s32 i;
    if (s->f8) {
        for (i = 0; i < 4; i++) {
            if (s->objs[i] != NULL) {
                s->objs[i]->f2();
            }
        }
        s->f7 = 1;
    }
}
#pragma thumb reset

struct UnkObj_0200a95c {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct UnkStruct_0200a95c_HudBoostLines_Hide {
    u8 pad[7];
    u8 f7;
    u8 f8;
    u8 pad9[0x2c - 9];
    UnkObj_0200a95c *objs[4];
};

#pragma thumb on
extern "C" void HudBoostLines_Hide(UnkStruct_0200a95c_HudBoostLines_Hide *s) {
    s32 i;
    if (s->f8) {
        for (i = 0; i < 4; i++) {
            if (s->objs[i] != NULL) {
                s->objs[i]->f3();
            }
        }
        s->f7 = 0;
    }
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline void SetPos_0200a984(Sprite *p, s32 x, s32 y)
{
    p->x = x;
    p->y = y;
}

static inline void SetScale_0200a984(Sprite *p, s32 v)
{
    p->scaleX = v;
    p->scaleY = v;
}

#pragma thumb on

void HudBoostLines_Randomize(HudBoostLines *o)
{
    Random *r;
    s32 i;

    r = &gRandom;
    o->pos[0].x = Rand32_w13(r, 0x100) << 12;
    o->pos[0].y = 0xc0000;
    o->pos[1].x = 0x100000;
    o->pos[1].y = Rand32_w13(r, 0xc0) << 12;
    o->pos[2].x = Rand32_w13(r, 0x100) << 12;
    o->pos[2].y = 0x1000;
    o->pos[3].x = 0;
    o->pos[3].y = Rand32_w13(r, 0xc0) << 12;
    for (i = 0; i < 4; i++) {
        if (o->lines[i] != 0) {
            SetPos_0200a984(o->lines[i], o->pos[i].x, o->pos[i].y);
            SetScale_0200a984(o->lines[i], Rand32_w13(r, 0x1000) + 0x800);
            o->lines[i]->rotation = (u16)(FX_Atan2Idx(0x60000 - o->pos[i].y, 0x80000 - o->pos[i].x) + 0x4000);
        }
    }
}

void HudBoostLines_ApplyBlend(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        G2x_SetBlendAlpha_((u32 *)DSREG(0x4000050), 0, 0xf, ((s32)*(u32 *)((u8 *)p0 + 0x3c) >> 0xc), (0x10 - ((s32)*(u32 *)((u8 *)p0 + 0x3c) >> 0xc)));
    }
}

#pragma thumb reset

