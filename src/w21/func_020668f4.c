// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u8 pad10[0xc];
    u32 f1c;
    u32 f20;
} UnkRec_020668f4;
typedef struct {
    u8 pad0[8];
    UnkRec_020668f4 *f8;
    u8 *fc;
} UnkArg_020668f4;
struct UnkObj_020668f4 {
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
    UnkArg_020668f4 *fd0;
    u32 fd4;
    u8 padd8[4];
    u8 *fdc;
    u8 pade0[4];
    u32 fe4;
    u8 pade8[0x11c - 0xe8];
    UnkRec_020668f4 *f11c;
    u8 f120;
    u8 f121;
    u16 f122;
};
extern "C" void func_02063218(UnkObj_020668f4 *o);
extern "C" u32 func_02062eec(u8 *p, u32 k);
extern "C" u32 func_02063c1c(void *b, u32 k);
extern "C" void func_020632c8(UnkObj_020668f4 *o, UnkArg_020668f4 *a);
extern u8 data_0210adb4[];
extern u8 data_02118bec[];
extern u8 data_02118be8;
#pragma thumb on
extern "C" UnkObj_020668f4 *func_020668f4(UnkObj_020668f4 *o, UnkArg_020668f4 *a) {
    func_02063218(o);
    *(void **)o = data_0210adb4;
    o->fdc = a->fc;
    o->fd0 = a;
    o->f11c = a->f8;
    o->f11c->f1c = func_02062eec(a->fc + 0x2ac, o->f11c->f8);
    o->fd4 = o->f11c->f1c;
    o->f11c->f20 = func_02063c1c(data_02118bec, o->f11c->fc);
    o->fe4 = o->f11c->f20;
    o->b6 = data_02118be8;
    o->f121 = 0;
    o->f120 = 0;
    o->f122 = 0;
    func_020632c8(o, a);
    o->v34();
    return o;
}
#pragma thumb reset
