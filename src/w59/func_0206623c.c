// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
} UnkRec_0206623c;
typedef struct {
    u8 pad0[8];
    UnkRec_0206623c *f8;
    u8 *fc;
} UnkArg_0206623c;
struct UnkObj_0206623c {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    UnkArg_0206623c *fd0;
    u32 fd4;
    u8 padd8[4];
    u8 *fdc;
    u8 pade0[4];
    u32 fe4;
    u8 pade8[0x11c - 0xe8];
    u32 f11c;
    UnkRec_0206623c *f120;
    u8 pad124[0x3c4 - 0x124];
    u16 f3c4;
    u8 pad3c6[2];
    u32 f3c8;
};
extern "C" void func_02063218(UnkObj_0206623c *o);
extern "C" u32 func_02062eec(u8 *p, u32 k);
extern "C" u32 func_02061370(void *b, u32 k);
extern "C" u32 func_020661f4(u8 *p, u32 k);
extern "C" u32 func_02063c1c(void *b, u32 k);
extern "C" void func_020632c8(UnkObj_0206623c *o, UnkArg_0206623c *a);
extern u8 data_0210ad08[];
extern u8 data_02118bd4[];
extern u8 data_02118bec[];
extern u8 data_02118be8;
#pragma thumb on
extern "C" UnkObj_0206623c *func_0206623c(UnkObj_0206623c *o, UnkArg_0206623c *a) {
    func_02063218(o);
    *(void **)o = data_0210ad08;
    o->fdc = a->fc;
    o->f11c = 0;
    o->fd0 = a;
    o->f120 = a->f8;
    o->f120->f1c = func_02062eec(a->fc + 0x2ac, o->f120->f8);
    o->fd4 = o->f120->f1c;
    o->f120->f14 = func_02061370(data_02118bd4, o->f120->f0);
    o->f120->f18 = func_020661f4(o->fdc + 0x2a4, o->f120->f4);
    o->f120->f24 = func_02063c1c(data_02118bec, o->f120->f10);
    o->f120->f20 = func_02063c1c(data_02118bec, o->f120->fc);
    o->fe4 = o->f120->f20;
    o->b6 = data_02118be8;
    o->f3c4 = 0;
    o->f3c8 = 0;
    func_020632c8(o, a);
    o->v34();
    return o;
}
#pragma thumb reset
