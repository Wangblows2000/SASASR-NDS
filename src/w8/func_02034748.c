// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHash_02034748 { u32 v; };

struct UnkObj_02034748 {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_02034748 {
    void *vtbl;
    u8 pad4[0x40 - 4];
    UnkObj_02034748 *f40;
    u8 pad44[0x140 - 0x44];
    void *f140;
    void *f144;
    void *f148;
};

extern "C" {

extern u8 data_02107304[];
extern void *data_021145c4;
extern char data_021074a0[];
extern void *data_021145cc;

void func_020051b0(void *, void *);
u32 func_0203b000(UnkHash_02034748 *h, const char *s);
void func_02005aac(void *, UnkHash_02034748);
void func_0200ef00(UnkStruct_02034748 *);

UnkStruct_02034748 *func_02034748(UnkStruct_02034748 *o)
{
    UnkHash_02034748 h;
    o->vtbl = data_02107304;
    if (o->f40 != 0) {
        if (o->f140 != NULL) {
            func_020051b0(data_021145c4, o->f140);
        }
        if (o->f144 != NULL) {
            func_020051b0(data_021145c4, o->f144);
        }
        if (o->f148 != NULL) {
            func_020051b0(data_021145c4, o->f148);
        }
        if (o->f40 != 0) {
            o->f40->v1();
        }
        o->f40 = 0;
        h.v = func_0203b000(&h, data_021074a0);
        func_02005aac(data_021145cc, h);
    }
    func_0200ef00(o);
    return o;
}

}

#pragma thumb reset
