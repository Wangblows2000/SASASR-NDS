// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkObj_0205ed90 {
    W18_VTABLE
};

struct UnkStruct_0205ed90 {
    u8 pad0[0xc];
    UnkObj_0205ed90 *fc;
    u8 pad10[0x14 - 0x10];
    u32 f14;
    void *f18;
    u8 pad1c[0x54 - 0x1c];
    u32 f54;
    u8 pad58[0x88 - 0x58];
    u8 f88;
    u8 pad89[0x8148 - 0x89];
    u32 f8148;
    void *f814c;
    u32 f8150;
};

extern "C" {

s32 func_0205e270(void);
void func_02057d74(void *a, void *b);
void func_0205e194(void *p);
void func_0205defc(u32 x);
void func_0205ded0(void);

void func_0205ed90(UnkStruct_0205ed90 *p) {
    func_0205e270();
    p->f54 = 0;
    if (p->fc != 0) {
        p->fc->v16();
        p->fc->v34();
        func_02057d74(p->f18, p->fc);
        p->fc = 0;
        p->f14 = 0;
    }
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        func_0205e194(p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
    if (p->f88) {
        p->f88 = 0;
        if (p->fc != 0) {
            p->fc->v20();
        }
    }
    func_0205defc(0);
    func_0205ded0();
}

}

#pragma thumb reset
