// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_020098f0 { u32 v; };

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

struct Part_020098f0 {
    u8 pad0[6];
    u8 f6;
};

struct Obj_020098f0 {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    Model_020098f0 *f18;
    Part_020098f0 *f1c;
    Part_020098f0 *f20;
};

extern "C" {

extern void *HudLapPosition_vtable[];
extern void *data_027e018c;

s32 NetManager_GetLinkType(void *);
void *_Znwm(u32);
Part_020098f0 *HudPositionCounter_ctor(void *, s32, s32, s32, s32, s32, s32);
Part_020098f0 *HudLapCounter_ctor(void *, s32, s32, s32, s32, s32, s32, u8);
void GetLocalizedSpriteName(s32, char *);
u32 NameHash_FromString(Hash_020098f0 *, const char *);
Model_020098f0 *Sprite_Load(const char *, Hash_020098f0, s32);
void Sprite_SetCell(Model_020098f0 *, s32);
Obj_020098f0 *HudLapPosition_ctor(Obj_020098f0 *o, s32 a1, s32 a2, s32 a3, s32 p4, s32 p5, s32 p6, u8 *p7);

}

#pragma thumb on

Obj_020098f0 *HudLapPosition_ctor(Obj_020098f0 *o, s32 a1, s32 a2, s32 a3, s32 p4, s32 p5, s32 p6, u8 *p7)
{
    char name[0x40];
    Hash_020098f0 h;
    Part_020098f0 *part;
    Model_020098f0 *m;

    o->vt = HudLapPosition_vtable;
    o->f1c = 0;
    o->f18 = 0;
    o->f20 = 0;
    if (NetManager_GetLinkType(data_027e018c) != 0) {
        p6 += 0x6000;
    }
    if (p7[0]) {
        part = (Part_020098f0 *)_Znwm(0x34);
        if (part != 0) {
            part = HudPositionCounter_ctor(part, a1, a2, a3, 1, p5, p6);
        }
        o->f1c = part;
        part->f6 = 0;
    }
    GetLocalizedSpriteName(a1, name);
    if (p7[0] && p7[1]) {
        h.v = NameHash_FromString(&h, name);
        m = Sprite_Load(name, h, 1);
        o->f18 = m;
        m->f10 = p5;
        m->f14 = p6 + 0xc000;
        Sprite_SetCell(o->f18, 2);
        o->f18->SetMode(2);
        o->f18->f24 = 0;
        p6 += 0x10000;
    }
    if (p7[1]) {
        part = (Part_020098f0 *)_Znwm(0x34);
        if (part != 0) {
            part = HudLapCounter_ctor(part, a1, a2, a3, 0, p5, p6, p7[0]);
        }
        o->f20 = part;
        part->f6 = 0;
    }
    o->f10 = p5;
    o->f14 = p6;
    o->f8 = 0;
    o->fc = 0;
    o->f7 = 0;
    return o;
}

#pragma thumb reset
