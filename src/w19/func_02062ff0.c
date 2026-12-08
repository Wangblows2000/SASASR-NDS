// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    void *f8;
    void *fc;
} UnkStruct_func_02062ff0_Sub;

typedef struct {
    u32 f0;
    u32 f4;
    UnkStruct_func_02062ff0_Sub *f8;
    u8 *fc;
} UnkStruct_func_02062ff0_Res;

typedef struct {
    void *vtbl;
    u8 pad4[0xca];
    u8 fce_lo : 6;
    u8 mode : 2;
    u8 fcf;
    UnkStruct_func_02062ff0_Res *fd0;
    void *fd4;
    u8 padd8[0xc];
    void *fe4;
    u8 pade8[0x34];
    UnkStruct_func_02062ff0_Sub *f11c;
} UnkStruct_func_02062ff0;

extern u8 data_0210a978[];
extern u8 data_02118bec[];
extern u8 data_02118be8;

void func_02063218(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res);
void *func_02062eec(void *tbl, u32 key);
void *func_02063c1c(void *reg, u32 key);
void func_020632c8(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res);

#pragma thumb on
UnkStruct_func_02062ff0 *func_02062ff0(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res) {
    UnkStruct_func_02062ff0_Sub *sub;
    func_02063218(o, res);
    o->vtbl = data_0210a978;
    o->fd0 = res;
    sub = res->f8;
    o->f11c = sub;
    o->f11c->f8 = func_02062eec(res->fc + 0x2ac, sub->f0);
    sub = o->f11c;
    o->fd4 = sub->f8;
    o->f11c->fc = func_02063c1c(data_02118bec, sub->f4);
    o->fe4 = o->f11c->fc;
    o->mode = data_02118be8;
    func_020632c8(o, res);
    return o;
}
#pragma thumb reset
