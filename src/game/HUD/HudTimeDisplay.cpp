// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudTimeDisplay.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/Hud.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);

struct Model_0200b87c {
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

struct Obj_0200b87c_HudTimeDisplay_ctor {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    Model_0200b87c *f18;
    Model_0200b87c *parts[8];
};

static inline void SetPos_0200b87c(Model_0200b87c *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

/* parts[i] with the index scaled by hand. The target shares i * 4 between the three
 * uses below but rebuilds o + i * 4 for each, so each use needs its own spelling;
 * three plain o->parts[i] become one shared address. */
#define PART_A(o, i) (*(Model_0200b87c **)((u8 *)(o) + (i) * 4 + 0x1c))
#define PART_B(o, i) (*(Model_0200b87c **)((u8 *)(o)->parts + (i) * 4))

#pragma thumb on

Obj_0200b87c_HudTimeDisplay_ctor *HudTimeDisplay_ctor(Obj_0200b87c_HudTimeDisplay_ctor *o, s32 a1, const char *n2, s32 mode, s32 a4, s32 x, s32 y)
{
    char name[0x40];
    NameHash h1;
    s32 i;
    Model_0200b87c *m;

    o->vt = HudTimeDisplay_vtable;
    o->f10 = x;
    o->f14 = y;
    o->f8 = a4;
    GetLocalizedSpriteName(a1, (s32)name);
    h1.hash = NameHash_FromString(&h1, (const s8 *)name);
    m = (Model_0200b87c *)Sprite_Load(name, h1, 2);
    o->f18 = m;
    SetPos_0200b87c(m, o->f10, o->f14);
    Sprite_SetCell((u8 *)o->f18, mode);
    o->f18->SetMode(mode);
    o->f18->f24 = 0;
    o->f10 += 0x25000;
    o->f14 -= 0x1000;
    for (i = 0; i < 8; i++) {
        NameHash h;
        Model_0200b87c **pp;
        h.hash = NameHash_FromString(&h, (const s8 *)n2);
        pp = &PART_A(o, i);
        Sprite_SetCell((u8 *)(*pp = (Model_0200b87c *)Sprite_Load(n2, h, 2)), 0);
        PART_B(o, i)->SetMode(0);
        SetPos_0200b87c(o->parts[i], o->f10, o->f14);
        o->parts[i]->f24 = 0;
    }
    o->fc = 0x0fffffff;
    o->f7 = 0;
    return o;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on

HudTimeDisplay *HudTimeDisplay_dtor(HudTimeDisplay *p) {
    s32 i;
    p->vtable = HudTimeDisplay_vtable;
    if (p->label != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)p->label);
    }
    for (i = 0; i < 8; i++) {
        if (p->digits[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->digits[i]);
        }
    }

    return p;
}

HudTimeDisplay *HudTimeDisplay_deletingDtor(HudTimeDisplay *p) {
    s32 i;
    p->vtable = HudTimeDisplay_vtable;
    if (p->label != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)p->label);
    }
    for (i = 0; i < 8; i++) {
        if (p->digits[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->digits[i]);
        }
    }
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void HudTimeDisplay_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudTimeDisplay_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudTimeDisplay_unk_0200b9c8(void) {
}

void HudTimeDisplay_unk_0200b9cc(void) {
}

#pragma thumb reset

struct Model_0200b9d0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void SetMode(s32);
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad18[0x30 - 0x18];
    s32 f30;
};

struct Obj_0200b9d0_HudTimeDisplay_Update {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    u32 fc;
    s32 f10;
    s32 f14;
    Model_0200b9d0 *f18;
    Model_0200b9d0 *parts[8];
};

static inline void SetPos_0200b9d0(Model_0200b9d0 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

#pragma thumb on

void HudTimeDisplay_Update(Obj_0200b9d0_HudTimeDisplay_Update *o, u8 *p)
{
    char buf[0xc];
    s32 digits[8];
    u32 t;
    s32 i;
    s32 j;
    s32 x;

    if (!o->f7) {
        return;
    }
    t = 0;
    switch (o->f8) {
    case 0:
        t = *(u32 *)(p + 0xa98);
        break;
    case 1:
        t = *(u32 *)(p + 0xaa8);
        break;
    case 2:
        t = *(u32 *)(p + 0xaa0);
        break;
    }
    if (t == (u32)-1) {
        t = 0;
    }
    if (o->fc == t) {
        return;
    }
    if (t > 0x57030) {
        t = 0x57030;
    }
    o->fc = t;
    OS_SPrintf(buf, data_02103954, t / 3600, (t % 3600) / 60, (t % 60) * 100 / 6);
    for (i = 7; i >= 0; i--) {
        if (buf[i] == ':') {
            digits[i] = 11;
        } else {
            digits[i] = buf[i] - '0';
        }
    }
    for (i = 0; i < 8; i++) {
        Sprite_SetCell((u8 *)o->parts[i], digits[i]);
        o->parts[i]->SetMode(digits[i]);
    }
    x = o->f10;
    for (j = 0; j < 8; j++) {
        SetPos_0200b9d0(o->parts[j], x, o->f14);
        x += kTimeDisplayGlyphWidths[o->parts[j]->f30] << 12;
    }
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on

void HudTimeDisplay_Draw(HudTimeDisplay *p) {
    s32 i;
    if (p->isShown) {
        if (p->label != NULL) {
            Sprite_Draw((Obj_0203d2ec *)p->label);
        }
        for (i = 0; i < 8; i++) {
            Sprite_Draw((Obj_0203d2ec *)p->digits[i]);
        }
    }
}

void HudTimeDisplay_Show(UnkStruct_0200baf8 *p) {
    s32 i;
    if (!p->active) {
        if (p->obj != NULL) {
            p->obj->vt[2](p->obj);
        }
        for (i = 0; i < 8; i++) {
            p->items[i]->vt[2](p->items[i]);
        }
        p->active = 1;
    }
}

void HudTimeDisplay_Hide(UnkStruct_0200bb28 *p) {
    s32 i;
    if (p->active) {
        if (p->obj != NULL) {
            p->obj->vt[3](p->obj);
        }
        for (i = 0; i < 8; i++) {
            p->items[i]->vt[3](p->items[i]);
        }
        p->active = 0;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

