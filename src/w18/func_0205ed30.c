// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkObj_0205ed30 {
    W18_VTABLE
};

struct UnkStruct_0205ed30 {
    u8 pad0[0xc];
    UnkObj_0205ed30 *fc;
    u8 pad10[0x14 - 0x10];
    u32 f14;
    void *f18;
    u8 pad1c[0x54 - 0x1c];
    u32 f54;
    u8 pad58[0x8148 - 0x58];
    u32 f8148;
    void *f814c;
    u32 f8150;
};

extern "C" {

s32 func_0205e270(void);
void func_02057d74(void *a, void *b);
void func_0205e194(void *p);

void func_0205ed30(UnkStruct_0205ed30 *p) {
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
}

}

#pragma thumb reset
