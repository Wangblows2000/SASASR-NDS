// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_02004fac_Data {
    u8 unk0[8];
    u32 unk8;
    u8 unkC[1];
} UnkStruct_02004fac_Data;

extern "C" {
extern u32 data_021145c4;
extern u32 data_021145cc;
extern u8 data_02103138[];
void *func_02005138(u32 ctx, UnkStruct_Handle4 id);
void *func_02038328(u32 size);
UnkStruct_02004fac_Data *func_02005b18(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
}

struct UnkStruct_02004fac {
    void *vtbl;
    u32 unk4;
    u32 unk8;
    UnkStruct_02004fac_Data *unkC;
    UnkStruct_Handle4 unk10;
    UnkStruct_Handle4 unk14;
    u32 *unk18;
    u32 unk1C;
    u32 *unk20;
    u32 unk24;
    u32 *unk28;
    u32 unk2C;

    static void *operator new(unsigned long size) { return func_02038328(size); }
    UnkStruct_02004fac(UnkStruct_Handle4 c) {
        unk4 = c.v;
        unk8 = 0;
        vtbl = data_02103138;
        unk10.v = -1;
        unk14.v = -1;
    }
};

extern "C" void func_020050b4(u32 ctx, UnkStruct_02004fac *p);

static inline UnkStruct_Handle4 Make_02004fac(u32 v) {
    UnkStruct_Handle4 h;
    h.v = v;
    return h;
}

extern "C" void *func_02004fac(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c) {
    UnkStruct_02004fac *p;
    void *r;
    UnkStruct_02004fac_Data *d;
    if (c.v == (u32)-1) {
        UnkStruct_Handle4 t;
        t.v = a.v + b.v;
        c = t;
    }
    r = func_02005138(data_021145c4, c);
    if (r != NULL) {
        return r;
    }
    p = new UnkStruct_02004fac(c);
    p->unk10 = a;
    p->unk14 = b;
    d = func_02005b18(data_021145cc, a, b);
    p->unkC = d;
    p->unk18 = (u32 *)(d->unkC + d->unk8 * 0x2c);
    p->unk1C = *p->unk18;
    p->unk18++;
    p->unk20 = p->unk18 + p->unk1C;
    p->unk24 = *p->unk20;
    p->unk20++;
    p->unk28 = p->unk20 + p->unk24;
    p->unk2C = *p->unk28;
    p->unk28++;
    func_020050b4(data_021145c4, p);
    return p;
}

#pragma thumb reset
