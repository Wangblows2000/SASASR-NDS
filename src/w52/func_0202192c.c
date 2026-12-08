// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0202192c {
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
    u8 padc[0x214 - 0xc];
    s32 f214;
};

extern "C" {

extern u8 *data_027e006c;
extern u8 *data_027e0074[];

s32 func_02031f28(u8 *);
void func_020213dc(UnkObj_0202192c *);
void func_02031f70(u8 *, s32, s32);
void func_0202156c(UnkObj_0202192c *);
void func_02030c44(u8 *, s32);
void func_02007898(void *);
void func_0200c688(void *, u8 *, s32);
void func_0200c6e0(void *, s32);
void func_02021550(UnkObj_0202192c *);
void func_020214b0(UnkObj_0202192c *);

void func_0202192c(UnkObj_0202192c *o)
{
    s32 r = 0;

    if (o->f8[0xacc] == 0) {
        r = func_02031f28(data_027e006c);
    }
    if (*(s32 *)(o->f8 + 0xb58) == 1) {
        o->f214++;
    }
    if (r <= 1) {
        func_020213dc(o);
    }
    if (o->f8[0xacc] != 0) {
        o->v31();
        func_0202156c(o);
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
    }
    o->v30();
    if (o->f8[0xacc] != 0) {
        if (*(s32 *)(o->f8 + 0xb58) < *(s32 *)(data_027e006c + 0x774)) {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 1);
        } else {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 0);
            func_02021550(o);
        }
        func_0200c6e0(*(void **)(data_027e006c + 0x5c), *(s32 *)(o->f8 + 0xb58));
    } else if (r == *(s32 *)(o->f8 + 0xb58)) {
        o->v27();
    }
    o->v30();
}

}

#pragma thumb reset
