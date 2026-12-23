// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200ae04 { u32 v; };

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

struct Obj_0200ae04 {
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

extern "C" {

extern void *HudPositionCounter_vtable[];
extern u8 kPositionCounterGlyphWidths[];

void GetLocalizedSpriteName(s32, char *);
u32 NameHash_FromString(Hash_0200ae04 *, const char *);
Model_0200ae04 *Sprite_Load(const char *, Hash_0200ae04, s32);
void Sprite_SetCell(Model_0200ae04 *, s32);
Obj_0200ae04 *HudPositionCounter_ctor(Obj_0200ae04 *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y);

}

static inline void SetPos_0200ae04(Model_0200ae04 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

#pragma thumb on

Obj_0200ae04 *HudPositionCounter_ctor(Obj_0200ae04 *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y)
{
    char name[0x40];
    Hash_0200ae04 h1;
    Hash_0200ae04 h2;
    Hash_0200ae04 h3;
    Hash_0200ae04 h4;
    Model_0200ae04 *m;

    o->vt = HudPositionCounter_vtable;
    GetLocalizedSpriteName(a1, name);
    h1.v = NameHash_FromString(&h1, name);
    m = Sprite_Load(name, h1, 1);
    o->f24 = m;
    m->f10 = x;
    m->f14 = y;
    Sprite_SetCell(o->f24, mode);
    o->f24->SetMode(mode);
    o->f24->f24 = 0;
    o->f1c = x + 0x18000;
    h2.v = NameHash_FromString(&h2, n2);
    m = Sprite_Load(n2, h2, 1);
    o->f28 = m;
    m->SetMode(0);
    SetPos_0200ae04(o->f28, x + 0x18000, y - 0x8000);
    o->f28->f24 = 0;
    x += 0x2c000;
    o->f20 = x;
    h3.v = NameHash_FromString(&h3, n3);
    m = Sprite_Load(n3, h3, 1);
    o->f2c = m;
    m->SetMode(10);
    Sprite_SetCell(o->f2c, 10);
    SetPos_0200ae04(o->f2c, x, y - 0x1000);
    o->f2c->f24 = 0;
    x += kPositionCounterGlyphWidths[0xa] << 12;
    h4.v = NameHash_FromString(&h4, n3);
    m = Sprite_Load(n3, h4, 1);
    o->f30 = m;
    m->SetMode(0);
    Sprite_SetCell(o->f30, 0);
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

#pragma thumb reset
