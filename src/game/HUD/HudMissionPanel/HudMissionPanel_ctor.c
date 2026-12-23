// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_020096ec {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(s32 a);
    u8 pad4[0x10 - 4];
    s32 f10;
    s32 f14;
    u8 pad18[0x24 - 0x18];
    s32 f24;
};

struct UnkChild_020096ec {
    u8 pad[6];
    u8 f6;
};

struct UnkStruct_020096ec {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u32 f8;
    u32 fc;
    UnkObj_020096ec *f10;
    void *f14;
    UnkChild_020096ec *f18;
};

extern "C" {
extern u8 HudMissionPanel_vtable[];
extern u8 data_02103550[];
u32 NameHash_FromString(u32 *p);
UnkObj_020096ec *Sprite_Load(s32 a, u32 b, s32 c);
void Sprite_SetCell(UnkObj_020096ec *o, s32 a);
void *_Znwm(u32 size);
UnkChild_020096ec *HudAimStars_ctor(void *p, s32 a, void *b, s32 c, s32 x, s32 y);
void *HudTimeLimit_ctor(void *p);
}

#pragma thumb on
extern "C" UnkStruct_020096ec *HudMissionPanel_ctor(UnkStruct_020096ec *s, s32 a1, s32 a2, s32 a3, s32 x, s32 y) {
    u32 v;
    void *p;
    UnkObj_020096ec *o;
    s->vt = HudMissionPanel_vtable;
    v = NameHash_FromString(&v);
    o = Sprite_Load(a1, v, 2);
    s->f10 = o;
    o->f10 = x;
    o->f14 = y;
    Sprite_SetCell(s->f10, 0);
    s->f10->f6(0);
    s->f10->f24 = 0;
    p = _Znwm(0x4c);
    if (p != NULL) {
        p = HudAimStars_ctor(p, a2, data_02103550, 2, x + 0x6000, y + 0x5000);
    }
    s->f18 = (UnkChild_020096ec *)p;
    s->f18->f6 = 1;
    p = _Znwm(0x24);
    if (p != NULL) {
        p = HudTimeLimit_ctor(p);
    }
    s->f14 = p;
    s->f8 = 0;
    s->fc = 0;
    s->f7 = 0;
    return s;
}
#pragma thumb reset
