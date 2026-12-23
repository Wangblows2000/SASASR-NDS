// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVObj_0202d7a4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(BOOL);
};

struct UnkStruct_0202d7a4 {
    u8 pad0[0x7a8];
    UnkVObj_0202d7a4 *f7a8;
    UnkVObj_0202d7a4 *f7ac;
    UnkVObj_0202d7a4 *f7b0;
    u8 pad7b4[0x8fc - 0x7b4];
    s32 f8fc;
    u8 pad900[0x975 - 0x900];
    u8 f975;
};

extern "C" {

void Racer_UpdateHealthProps(UnkStruct_0202d7a4 *);

void Racer_SetHealth(UnkStruct_0202d7a4 *o, s32 mode)
{
    if (o->f975 != 0) {
        mode = 0;
    }
    if (o->f8fc != mode) {
        o->f8fc = mode;
        if (o->f7a8 != NULL) {
            o->f7a8->v14(mode == 1);
        }
        if (o->f7a8 != NULL) {
            o->f7ac->v14(mode == 2);
        }
        if (o->f7a8 != NULL) {
            o->f7b0->v14(mode == 3);
        }
        Racer_UpdateHealthProps(o);
    }
}

}

#pragma thumb reset
