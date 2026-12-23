// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct VObj_020290b0 {
    virtual void v0();
    virtual void v1();
};

struct Sub_020290b0 {
    u8 pad0[4];
    u8 f4;
};

struct UnkStruct_020290b0 {
    u8 pad0[0x40];
    Sub_020290b0 *f40;
    u8 pad44[0x76c - 0x44];
    void *f76c;
    u8 pad770[0x8ac - 0x770];
    s32 f8ac;
    u8 pad8b0[0xc4c - 0x8b0];
    VObj_020290b0 *fc4c;
    u8 fc50;
    u8 fc51;
    u8 fc52;
};

struct Tex_020290b0 {
    u8 f0;
};

extern "C" {
extern Tex_020290b0 sRacerShared;
void Racer_LoadAllStarModel(UnkStruct_020290b0 *p);
void ASFXProp_SetState(void *p, int state);
}

#pragma thumb on

extern "C" void Racer_SetAllStarModel(UnkStruct_020290b0 *p, u8 v)
{
    if (p->fc51 == 0)
        return;
    p->fc50 = v;
    p->f8ac = 0;
    if (*(volatile u8 *)&p->fc50 != 0) {
        p->f40->f4 = 0;
        Racer_LoadAllStarModel(p);
        if (p->f76c != 0)
            ASFXProp_SetState(p->f76c, 1);
        return;
    }
    p->f40->f4 = 1;
    if (p->fc4c != 0)
        p->fc4c->v1();
    p->fc4c = 0;
    sRacerShared.f0 = 0;
    p->fc52 = 0;
    if (p->f76c != 0)
        ASFXProp_SetState(p->f76c, 6);
}

#pragma thumb reset
