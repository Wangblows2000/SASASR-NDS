// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205eb8c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a();
    virtual void v1b(u8 vol);
};

struct UnkStruct_0205eb8c {
    u8 pad0[0xc];
    u8 fc[0x8c - 0xc];
    u32 f8c;
    u32 f90;
};

extern "C" {

extern u8 *data_027e0064;

UnkObj_0205eb8c *func_0205e478(void);
void func_0205e30c(u16 v);
void func_0205f264(void *p);
void func_0205defc(u32 x);
void *func_02056740(void);
void *func_02056754(void);
void func_020565c8(void *p);
void func_0205f0a8(UnkStruct_0205eb8c *p);

void func_0205eb8c(UnkStruct_0205eb8c *p, u32 x) {
    void *a;
    void *b;
    u8 t;
    func_0205e478()->v1b(data_027e0064[0x11e] * 10);
    t = data_027e0064[0x11f];
    if (t == 0) {
        func_0205e30c(10000);
    } else {
        func_0205e30c((10 - t) * 500);
    }
    func_0205f264(p->fc);
    func_0205defc(x);
    if (p->f8c != 0) {
        if (++p->f90 == p->f8c) {
            p->f8c = 0;
        }
    }
    a = func_02056740();
    b = func_02056754();
    func_020565c8(a);
    func_020565c8(b);
    func_0205f0a8(p);
}

}

#pragma thumb reset
