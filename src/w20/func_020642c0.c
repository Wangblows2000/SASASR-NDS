// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkSub_020642c0 {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 padc[8];
    void *f14;
    void *f18;
    u8 pad1c[4];
    u32 f20;
};

struct UnkDef_020642c0 {
    u8 pad0[8];
    UnkSub_020642c0 *f8;
    u8 *fc;
};

struct UnkStruct_020642c0 {
    W20_VTABLE
    u8 pad4[0xcc];
    UnkDef_020642c0 *fd0;
    void *fd4;
    u8 padd8[4];
    u8 *fdc;
    u8 pade0[4];
    void *fe4;
    u8 pade8[0x180 - 0xe8];
    UnkSub_020642c0 *f180;
    u8 pad184[4];
    void *f188;
};

extern u8 data_0210aad0[];
extern u8 data_02118bec[];
extern u8 data_02118c6c[];
extern "C" void func_02063218(UnkStruct_020642c0 *);
extern "C" void *func_02062eec(void *, u32);
extern "C" void *func_02063c1c(void *, u32);
extern "C" void *func_020675b8(void *, u32);
extern "C" void *func_02038328(u32);
extern "C" void *func_020699d4(void *, u32, void *);

extern "C" UnkStruct_020642c0 *func_020642c0(UnkStruct_020642c0 *p, UnkDef_020642c0 *def) {
    func_02063218(p);
    *(u8 **)p = data_0210aad0;
    p->fdc = def->fc;
    p->fd0 = def;
    p->f180 = def->f8;
    p->f180->f14 = func_02062eec(def->fc + 0x2ac, p->f180->f4);
    p->fd4 = p->f180->f14;
    p->f180->f18 = func_02063c1c(data_02118bec, p->f180->f8);
    p->fe4 = p->f180->f18;
    p->v34();
    if (p->fdc != 0) {
        void *r = func_020675b8(data_02118c6c, p->f180->f0);
        void *o = func_02038328(0x30);
        if (o != 0) {
            o = func_020699d4(o, p->f180->f20, r);
        }
        p->f188 = o;
    }
    p->v20();
    return p;
}

#pragma thumb reset
