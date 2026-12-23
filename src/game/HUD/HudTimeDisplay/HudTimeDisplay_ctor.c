// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200b87c { u32 v; };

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

struct Obj_0200b87c {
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

extern "C" {

extern void *HudTimeDisplay_vtable[];

void GetLocalizedSpriteName(s32, char *);
u32 NameHash_FromString(Hash_0200b87c *, const char *);
Model_0200b87c *Sprite_Load(const char *, Hash_0200b87c, s32);
void Sprite_SetCell(Model_0200b87c *, s32);
Obj_0200b87c *HudTimeDisplay_ctor(Obj_0200b87c *o, s32 a1, const char *n2, s32 mode, s32 a4, s32 x, s32 y);

}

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

Obj_0200b87c *HudTimeDisplay_ctor(Obj_0200b87c *o, s32 a1, const char *n2, s32 mode, s32 a4, s32 x, s32 y)
{
    char name[0x40];
    Hash_0200b87c h1;
    s32 i;
    Model_0200b87c *m;

    o->vt = HudTimeDisplay_vtable;
    o->f10 = x;
    o->f14 = y;
    o->f8 = a4;
    GetLocalizedSpriteName(a1, name);
    h1.v = NameHash_FromString(&h1, name);
    m = Sprite_Load(name, h1, 2);
    o->f18 = m;
    SetPos_0200b87c(m, o->f10, o->f14);
    Sprite_SetCell(o->f18, mode);
    o->f18->SetMode(mode);
    o->f18->f24 = 0;
    o->f10 += 0x25000;
    o->f14 -= 0x1000;
    for (i = 0; i < 8; i++) {
        Hash_0200b87c h;
        Model_0200b87c **pp;
        h.v = NameHash_FromString(&h, n2);
        pp = &PART_A(o, i);
        Sprite_SetCell(*pp = Sprite_Load(n2, h, 2), 0);
        PART_B(o, i)->SetMode(0);
        SetPos_0200b87c(o->parts[i], o->f10, o->f14);
        o->parts[i]->f24 = 0;
    }
    o->fc = 0x0fffffff;
    o->f7 = 0;
    return o;
}

#pragma thumb reset
