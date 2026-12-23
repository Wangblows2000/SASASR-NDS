// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct VObj_0202c5c4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(BOOL on);
};

struct UnkStruct_0202c5c4 {
    u8 pad0[0x7a8];
    VObj_0202c5c4 *f7a8;
    VObj_0202c5c4 *f7ac;
    VObj_0202c5c4 *f7b0;
    u8 pad7b4[0x7e8 - 0x7b4];
    u8 f7e8;
    u8 pad7e9[0x810 - 0x7e9];
    u8 f810;
    u8 pad811[0x8fc - 0x811];
    s32 f8fc;
    u8 pad900[0x975 - 0x900];
    u8 f975;
    u8 pad976[0xba5 - 0x976];
    u8 fba5;
};

extern "C" void Racer_UpdateHealthProps(UnkStruct_0202c5c4 *p);

#pragma thumb on

static inline void SetMode_0202c5c4(UnkStruct_0202c5c4 *p, s32 m)
{
    if (p->f8fc != m) {
        p->f8fc = m;
        if (p->f7a8 != 0)
            p->f7a8->v14(m == 1);
        if (p->f7a8 != 0)
            p->f7ac->v14(m == 2);
        if (p->f7a8 != 0)
            p->f7b0->v14(m == 3);
        Racer_UpdateHealthProps(p);
    }
}

extern "C" void Racer_OnDisconnected(UnkStruct_0202c5c4 *p)
{
    p->fba5 = 1;
    if (p->f975 != 0)
        return;
    p->f975 = 1;
    {
        s32 m = 0;
        p->f7e8 = 0;
        if (p->f975)
            m = 0;
        SetMode_0202c5c4(p, m);
    }
    p->f810 = 0;
}

#pragma thumb reset
