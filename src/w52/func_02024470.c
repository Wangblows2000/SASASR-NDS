// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkEnt_02024470 {
    u8 pad0[0x64];
    s32 f64;
};

struct UnkObj_02024470 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    u8 *f4;
    u8 *f8;
    u8 fc[4];
    s32 f10[4];
    u32 f20;
    UnkEnt_02024470 *f24[4];
};

extern "C" {

extern u8 *data_027e006c;
extern u8 *data_027e0074[];

s32 func_02021150(void *);
void func_02020900(u8 *, s32, s32);
void func_02007690(void *);
void func_0200c45c(void *, s32, s32);
void func_02021420(UnkObj_02024470 *);
void func_020215d0(UnkObj_02024470 *, s32);
BOOL func_02031f90(u8 *);
s32 func_02031f28(u8 *);
void func_020208e0(u8 *, s32, s32, s32);
void func_020243b8(UnkObj_02024470 *);
void func_020247d0(UnkObj_02024470 *);
void *func_02043154(void *);
s32 func_02041fa4(void *);
void func_02029940(u8 *, s32);
void func_0202b428(u8 *, s32, s32);
void func_0200da38(void *, s32);
extern void *data_027e018c;
extern u8 *data_027e0064;
void func_0200c778(void *);
extern void *data_021145fc;
void func_02031f70(u8 *, s32, s32);
void func_0202156c(UnkObj_02024470 *);
void func_02030c44(u8 *, s32);
void func_02007898(void *);
void func_0200c688(void *, u8 *, s32);
void func_0200c6e0(void *, s32);
void func_02021550(UnkObj_02024470 *);
void func_020214b0(UnkObj_02024470 *);

void func_02024470(UnkObj_02024470 *o)
{
    s32 r = func_02031f28(data_027e006c);
    s32 v;

    func_020243b8(o);
    if (r <= 1 && o->f8[0xacc] == 0) {
        if (func_02041fa4(func_02043154(data_027e018c)) != 0 || o->f20++ >= 10) {
            func_02029940(o->f8, 0x708);
            func_0202b428(o->f8, 1, 0);
        }
    }
    if (o->f8[0xacc] != 0) {
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
        o->f20 = *(u32 *)0x02fffc3c;
        func_0200da38(*(void **)(data_027e006c + 0x58), *(s32 *)(o->f8 + 0xb58));
    }
    func_020247d0(o);
    v = o->f10[*(s32 *)(o->f8 + 0x69c)];
    func_020208e0(o->f8 + 0x7b4, 6, v, 1);
    func_020208e0(o->f8 + 0x7b4, 10, v, 1);
    if (o->f8[0xacc] != 0) {
        o->v31();
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
    }
    o->v30();
}

}

#pragma thumb reset
