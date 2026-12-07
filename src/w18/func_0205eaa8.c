// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205eaa8 {
    virtual void v0();
};

struct UnkSub_0205eaa8 {
    u32 f0;
    UnkObj_0205eaa8 *f4;
    u8 pad8[0x10 - 8];
    u32 f10;
    u8 pad14[0x48 - 0x14];
    u32 f48;
    u8 f4c[4];
};

struct UnkStruct_0205eaa8 {
    void *vtbl;
    u8 pad4[0xc - 4];
    UnkSub_0205eaa8 sub;
};

extern "C" {

extern u8 data_0210a580[];

void func_02005334(void *p);
void func_02038344(void *p);

UnkStruct_0205eaa8 *func_0205eaa8(UnkStruct_0205eaa8 *p) {
    UnkSub_0205eaa8 *q;
    p->vtbl = data_0210a580;
    q = &p->sub;
    q->f4->v0();
    q->f4 = 0;
    if (q->f10 != 0) {
        q->f10 = 0;
    }
    q->f48 = 0;
    func_02005334(q->f4c);
    func_02038344(p);
    return p;
}

}

#pragma thumb reset
