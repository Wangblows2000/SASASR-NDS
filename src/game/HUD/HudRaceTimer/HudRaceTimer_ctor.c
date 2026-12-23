// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200c470 { u32 v; };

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

struct Part_0200c470 {
    u8 pad0[6];
    u8 f6;
};

struct Obj_0200c470 {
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

extern void *HudRaceTimer_vtable[];

void *_Znwm(u32);
u32 NameHash_FromString(Hash_0200c470 *, const char *);
Model_0200c470 *Sprite_Load(const char *, Hash_0200c470, s32);
void Sprite_SetCell(Model_0200c470 *, s32);
Part_0200c470 *HudTimeDisplay_ctor(void *, s32, const char *, s32, s32, s32, s32);
Obj_0200c470 *HudRaceTimer_ctor(Obj_0200c470 *o, const char *name, s32 a2, const char *a3, s32 a4, s32 x, s32 y);

}

#pragma thumb on

Obj_0200c470 *HudRaceTimer_ctor(Obj_0200c470 *o, const char *name, s32 a2, const char *a3, s32 a4, s32 x, s32 y)
{
    Hash_0200c470 h;
    Model_0200c470 *m;
    Part_0200c470 *p;

    o->vt = HudRaceTimer_vtable;
    h.v = NameHash_FromString(&h, name);
    m = Sprite_Load(name, h, 2);
    o->f18 = m;
    m->f10 = x;
    m->f14 = y;
    Sprite_SetCell(o->f18, 0);
    o->f18->SetMode(0);
    o->f18->f24 = 0;
    p = (Part_0200c470 *)_Znwm(0x3c);
    if (p != 0) {
        p = HudTimeDisplay_ctor(p, a2, a3, 0, 0, x + 0x5000, y + 0x6000);
    }
    o->f1c = p;
    p->f6 = 1;
    p = (Part_0200c470 *)_Znwm(0x3c);
    if (p != 0) {
        p = HudTimeDisplay_ctor(p, a2, a3, 1, 2, x + 0x82000, y + 0x6000);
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

#pragma thumb reset
