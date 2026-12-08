// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u32 f0;
    u32 f4;
} UnkRec_02066f08;
typedef struct {
    u8 pad0[8];
    UnkRec_02066f08 *f8;
    u8 *fc;
} UnkArg_02066f08;
struct UnkObj_02066f08 {
    W20_VTABLE
    u8 pad4[0x2c];
    u8 f30[0xd0 - 0x30];
    UnkArg_02066f08 *fd0;
    u32 fd4;
    u8 padd8[0x15c - 0xd8];
    UnkRec_02066f08 *f15c;
};
extern "C" void func_02063218(UnkObj_02066f08 *o);
extern "C" u32 func_02062eec(u8 *p, u32 k);
extern "C" u32 func_020627bc(u32 a, u32 b);
extern "C" void func_02061cc4(void *p, u32 v);
extern "C" void func_020632c8(UnkObj_02066f08 *o, UnkArg_02066f08 *a);
extern u8 data_0210ae70[];
#pragma thumb on
extern "C" UnkObj_02066f08 *func_02066f08(UnkObj_02066f08 *o, UnkArg_02066f08 *a) {
    func_02063218(o);
    *(void **)o = data_0210ae70;
    o->fd0 = a;
    o->f15c = a->f8;
    o->f15c->f4 = func_02062eec(a->fc + 0x2ac, o->f15c->f0);
    o->fd4 = o->f15c->f4;
    func_02061cc4(o->f30, func_020627bc(o->fd4, 0));
    func_020632c8(o, a);
    o->v34();
    return o;
}
#pragma thumb reset
