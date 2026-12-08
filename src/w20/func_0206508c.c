// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkSub_0206508c {
    u32 f0;
    void *f4;
};

struct UnkDef_0206508c {
    u8 pad0[8];
    UnkSub_0206508c *f8;
    u8 *fc;
};

struct UnkStruct_0206508c {
    W20_VTABLE
    u8 pad4[0xcc];
    UnkDef_0206508c *fd0;
    void *fd4;
    u8 padd8[0x11c - 0xd8];
    UnkSub_0206508c *f11c;
};

extern u8 data_0210ab7c[];
extern "C" void func_02063218(UnkStruct_0206508c *);
extern "C" void *func_02062eec(void *, u32);
extern "C" void func_020632c8(UnkStruct_0206508c *, UnkDef_0206508c *);

extern "C" UnkStruct_0206508c *func_0206508c(UnkStruct_0206508c *p, UnkDef_0206508c *def) {
    func_02063218(p);
    *(u8 **)p = data_0210ab7c;
    p->fd0 = def;
    p->f11c = def->f8;
    p->f11c->f4 = func_02062eec(def->fc + 0x2ac, p->f11c->f0);
    p->fd4 = p->f11c->f4;
    func_020632c8(p, def);
    p->v34();
    p->v17();
    return p;
}

#pragma thumb reset
