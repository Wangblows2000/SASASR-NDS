// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200aaf4 { u32 v; };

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

struct Obj_0200aaf4 {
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

extern "C" {

extern void *HudLapCounter_vtable[];

void GetLocalizedSpriteName(s32, char *);
u32 NameHash_FromString(Hash_0200aaf4 *, const char *);
Model_0200aaf4 *Sprite_Load(const char *, Hash_0200aaf4, s32);
void Sprite_SetCell(Model_0200aaf4 *, s32);
Obj_0200aaf4 *HudLapCounter_ctor(Obj_0200aaf4 *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y, u8 flag);

}

static inline void SetPos_0200aaf4(Model_0200aaf4 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

#pragma thumb on

Obj_0200aaf4 *HudLapCounter_ctor(Obj_0200aaf4 *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y, u8 flag)
{
    char name[0x40];
    Hash_0200aaf4 h1;
    Hash_0200aaf4 h2;
    Hash_0200aaf4 h3;
    Hash_0200aaf4 h4;
    Model_0200aaf4 *m;

    o->vt = HudLapCounter_vtable;
    o->f7 = flag;
    GetLocalizedSpriteName(a1, name);
    h1.v = NameHash_FromString(&h1, name);
    m = Sprite_Load(name, h1, 1);
    o->f24 = m;
    m->f10 = x;
    m->f14 = y;
    Sprite_SetCell(o->f24, mode);
    o->f24->SetMode(mode);
    o->f24->f24 = 0;
    if (o->f7) {
        y += 0x1000;
    } else {
        y -= 0x8000;
    }
    o->f14 = x + 0x18000;
    h2.v = NameHash_FromString(&h2, n2);
    m = Sprite_Load(n2, h2, 1);
    o->f28 = m;
    Sprite_SetCell(m, 0);
    o->f28->SetMode(0);
    SetPos_0200aaf4(o->f28, x + 0x18000, y);
    o->f28->f24 = 0;
    if (!o->f7) {
        y += 0x7000;
    }
    o->f18 = x + 0x2c000;
    h3.v = NameHash_FromString(&h3, n3);
    m = Sprite_Load(n3, h3, 1);
    o->f2c = m;
    Sprite_SetCell(m, 10);
    o->f2c->SetMode(10);
    SetPos_0200aaf4(o->f2c, x + 0x2c000, y);
    o->f2c->f24 = 0;
    h4.v = NameHash_FromString(&h4, n3);
    m = Sprite_Load(n3, h4, 1);
    o->f30 = m;
    Sprite_SetCell(m, 0);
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

#pragma thumb reset
