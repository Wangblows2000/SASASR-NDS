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

extern void *data_02103570[];
extern void *data_027e018c;

s32 func_02042fb8(void *);
void *func_02038328(u32);
Part_020098f0 *func_0200ae04(void *, s32, s32, s32, s32, s32, s32);
Part_020098f0 *func_0200aaf4(void *, s32, s32, s32, s32, s32, s32, u8);
void func_02006d90(s32, char *);
u32 func_0203b000(Hash_020098f0 *, const char *);
Model_020098f0 *func_0203ec04(const char *, Hash_020098f0, s32);
void func_0203d2dc(Model_020098f0 *, s32);
Obj_020098f0 *func_020098f0(Obj_020098f0 *o, s32 a1, s32 a2, s32 a3, s32 p4, s32 p5, s32 p6, u8 *p7);

}

#pragma thumb on

Obj_020098f0 *func_020098f0(Obj_020098f0 *o, s32 a1, s32 a2, s32 a3, s32 p4, s32 p5, s32 p6, u8 *p7)
{
    char name[0x40];
    Hash_020098f0 h;
    Part_020098f0 *part;
    Model_020098f0 *m;

    o->vt = data_02103570;
    o->f1c = 0;
    o->f18 = 0;
    o->f20 = 0;
    if (func_02042fb8(data_027e018c) != 0) {
        p6 += 0x6000;
    }
    if (p7[0]) {
        part = (Part_020098f0 *)func_02038328(0x34);
        if (part != 0) {
            part = func_0200ae04(part, a1, a2, a3, 1, p5, p6);
        }
        o->f1c = part;
        part->f6 = 0;
    }
    func_02006d90(a1, name);
    if (p7[0] && p7[1]) {
        h.v = func_0203b000(&h, name);
        m = func_0203ec04(name, h, 1);
        o->f18 = m;
        m->f10 = p5;
        m->f14 = p6 + 0xc000;
        func_0203d2dc(o->f18, 2);
        o->f18->SetMode(2);
        o->f18->f24 = 0;
        p6 += 0x10000;
    }
    if (p7[1]) {
        part = (Part_020098f0 *)func_02038328(0x34);
        if (part != 0) {
            part = func_0200aaf4(part, a1, a2, a3, 0, p5, p6, p7[0]);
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
