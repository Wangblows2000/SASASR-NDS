// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200a080 { u32 v; };

struct Model_0200a080 {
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

struct Obj_0200a080 {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    s32 fc;
    s32 f10;
    Model_0200a080 *f14;
    Model_0200a080 *f18[10];
    s32 f40;
    s32 f44;
    s32 f48;
};

extern "C" {

extern void *data_021035d8[];

void func_02006d90(s32, char *);
u32 func_0203b000(Hash_0200a080 *, const char *);
Model_0200a080 *func_0203ec04(const char *, Hash_0200a080, s32);
void func_0203d2dc(Model_0200a080 *, s32);
Obj_0200a080 *func_0200a080(Obj_0200a080 *o, s32 a1, const char *name2, s32 mode, s32 p4, s32 p5);

}

#pragma thumb on

static inline void SetPos_0200a080(Model_0200a080 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

static inline void InitA(void *ov, s32 i) { Obj_0200a080 *o = (Obj_0200a080 *)ov; o->f18[i]->SetMode(0); }
static inline void Init2(void *ov, s32 i) { Obj_0200a080 *o = (Obj_0200a080 *)ov; SetPos_0200a080(o->f18[i], o->fc, o->f10); o->f18[i]->f24 = 0; }
Obj_0200a080 *func_0200a080(Obj_0200a080 *o, s32 a1, const char *name2, s32 mode, s32 p4, s32 p5)
{
    char name[0x40];
    Hash_0200a080 h1;
    Hash_0200a080 h2;
    Model_0200a080 *m;
    s32 i;

    o->vt = data_021035d8;
    o->fc = p4;
    o->f10 = p5;
    func_02006d90(a1, name);
    h1.v = func_0203b000(&h1, name);
    m = func_0203ec04(name, h1, 2);
    o->f14 = m;
    SetPos_0200a080(m, o->fc, o->f10);
    func_0203d2dc(o->f14, mode);
    o->f14->SetMode(mode);
    o->f14->f24 = 0;
    o->fc += 0x30000;
    o->f10 += 0x6000;
    for (i = 0; i < 10; i++) {
        h2.v = func_0203b000(&h2, name2);
        o->f18[i] = func_0203ec04(name2, h2, 2);
        func_0203d2dc(o->f18[i], 0);
        InitA(o, i);
        Init2(o, i);
    }
    o->f8 = -1;
    o->f7 = 0;
    o->f40 = 0;
    o->f44 = 0;
    o->f48 = 0;
    return o;
}

#pragma thumb reset
