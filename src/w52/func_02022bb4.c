// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkEnt_02022bb4 {
    u8 pad0[0x64];
    s32 f64;
};

struct UnkObj_02022bb4 {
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
    union {
        u8 fc[8];
        s32 fc_cnt;
    };
    UnkEnt_02022bb4 *f14[(0x214 - 0x14) / 4];
    s32 f214;
};

extern "C" {

extern u8 *data_027e006c;
extern u8 *data_027e0074[];

BOOL func_02020fd0(void *, u8 *, UnkEnt_02022bb4 *);
void func_0205e118(u32, s32, s32);
void func_02022d3c(UnkObj_02022bb4 *, s32);
void func_0200c734(void *);
void func_02020900(u8 *, s32, s32);
void func_02007690(void *);
void func_0200c45c(void *, s32, s32);
void func_02021420(UnkObj_02022bb4 *);
void func_020215d0(UnkObj_02022bb4 *, s32);
BOOL func_02031f90(u8 *);
void func_0200c778(void *);
extern void *data_021145fc;
void func_02031f70(u8 *, s32, s32);
void func_0202156c(UnkObj_02022bb4 *);
void func_02030c44(u8 *, s32);
void func_02007898(void *);
void func_0200c688(void *, u8 *, s32);
void func_0200c6e0(void *, s32);
void func_02021550(UnkObj_02022bb4 *);
void func_020214b0(UnkObj_02022bb4 *);

void func_02022bb4(UnkObj_02022bb4 *o)
{
    if (o->f8[0xacc] == 0 && o->fc_cnt > 0 && func_02020fd0(&o->fc, o->f8, o->f14[o->f214])) {
        func_02020900(o->f8 + 0x7b4, 6, 1);
        func_0205e118(0x9dcfa1d2, 0, 0);
        func_02007690(*(void **)(data_027e006c + 0x4c));
        func_02022d3c(o, 0);
        func_0200c45c(data_021145fc, 10, 2);
    }
    func_020215d0(o, 1);
    if (o->f8[0xacc] != 0) {
        o->v31();
        func_0202156c(o);
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (*(s32 *)(o->f8 + 0x7e0) >= 1) {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 1);
            func_0200c778(*(void **)(data_027e006c + 0x5c));
        } else {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 0);
            func_0200c734(*(void **)(data_027e006c + 0x5c));
            func_02021550(o);
        }
    }
    o->v27();
}

}

#pragma thumb reset
