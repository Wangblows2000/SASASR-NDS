// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

struct UnkStruct_020616f4_Sub {
    u32 f0;
    u32 f4;
    u32 f8;
    void *fc;
    void *f10;
    void *f14;
};

struct UnkStruct_020616f4_Res {
    u32 f0;
    u32 f4;
    UnkStruct_020616f4_Sub *f8;
    u8 *fc;
};

struct UnkStruct_020616f4 {
    void *vtbl;
    u8 pad4[0xca];
    u8 fce_lo : 6;
    u8 mode : 2;
    u8 fcf;
    UnkStruct_020616f4_Res *fd0;
    void *fd4;
    u8 padd8[0x7c];
    UnkStruct_020616f4_Sub *f154;
};

extern "C" {
extern u8 data_0210a774[];
extern u8 data_02118bec[];
extern u8 data_02118be8;
void func_02063218(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res);
void *func_02062eec(void *tbl, u32 key);
void *func_02063c1c(void *reg, u32 key);
void func_020632c8(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res);
}

#pragma thumb on
extern "C" UnkStruct_020616f4 *func_020616f4(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res) {
    UnkStruct_020616f4_Sub *sub;
    func_02063218(o, res);
    o->vtbl = data_0210a774;
    o->fd0 = res;
    sub = res->f8;
    o->f154 = sub;
    o->f154->fc = func_02062eec(res->fc + 0x2ac, sub->f0);
    sub = o->f154;
    o->fd4 = sub->fc;
    o->f154->f14 = func_02063c1c(data_02118bec, sub->f8);
    o->mode = data_02118be8;
    func_020632c8(o, res);
    o->f154->f10 = func_02063c1c(data_02118bec, o->f154->f4);
    ((W19TextObj *)o)->Fail();
    return o;
}
#pragma thumb reset
