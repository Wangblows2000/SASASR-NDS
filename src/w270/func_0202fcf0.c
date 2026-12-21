// func_0202fcf0 main 0x0202fcf0: diff 85 bytes, 54 insns, 244/244 bytes, cc dsi/1.1, from src/w174/func_0202fcf0.c 2026-12-13T22:47:04
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_0202fcf0 {
    fx32 x, y, z;
    Vec_0202fcf0() {}
    Vec_0202fcf0(fx32 a, fx32 b, fx32 c) { x = a; y = b; z = c; }
};

struct Blk_0202fcf0 {
    s32 w[9];
};

struct UnkStruct_0202fcf0 {
    void *vtbl;
    u8 pad4[0x48 - 0x4];
    s32 f48;
    u8 pad4c[0x64 - 0x4c];
    s32 f64;
    u8 pad68[0x168 - 0x68];
    s32 f168;
    u8 pad16c[0x26c - 0x16c];
    s32 f26c;
    s32 f270;
    u8 pad274[0x78c - 0x274];
    u8 f78c;
    u8 f78d;
    u8 f78e;
    u8 f78f;
    s32 f790;
    u8 f794;
    u8 pad795[3];
    s32 f798;
    u8 pad79c[0x7a4 - 0x79c];
    u8 f7a4;
    u8 pad7a5[0x7ac - 0x7a5];
    s32 f7ac;
    s32 f7b0;
    s32 f7b4;
    u8 pad7b8[0x7d0 - 0x7b8];
    Vec_0202fcf0 vecs[4];
    Blk_0202fcf0 blks[4];
    u8 pad890[0x890 - 0x890];
    u8 f890;
};

extern "C" {
extern u8 data_02106d2c[];
extern void *data_027e0074[];
extern const Blk_0202fcf0 data_020ec77c;
extern void *data_027e0070;
}

#pragma thumb on

static inline void VecSet_0202fcf0(Vec_0202fcf0 *v, fx32 x, fx32 y, fx32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

extern "C" UnkStruct_0202fcf0 *func_0202fcf0(UnkStruct_0202fcf0 *p)
{
    s32 i;
    p->vtbl = data_02106d2c;
    p->f78c = 0;
    p->f78e = 0;
    p->f794 = 1;
    p->f78d = 1;
    p->f78f = 0;
    p->f64 = 0;
    p->f168 = 0;
    p->f26c = 0;
    p->f270 = 0;
    p->f48 = 0;
    p->f798 = 0;
    p->f790 = -1;
    p->f7b0 = 0;
    p->f7b4 = 0;
    p->f7a4 = 0;
    p->f7ac = 0;
    for (i = 0; i < 8; i++)
        data_027e0074[i] = 0;
    p->f890 = 0;
    {
        fx32 v[3];
        Blk_0202fcf0 m;
        i = 0;
        m = data_020ec77c;
        for (; i < 4; i++) {
            VecSet_0202fcf0((Vec_0202fcf0 *)v, 0, 0, 0);
            p->vecs[i].x = v[0];
            p->vecs[i].y = v[1];
            p->vecs[i].z = v[2];
            p->blks[i] = m;
        }
    }
    data_027e0070 = 0;
    return p;
}

#pragma thumb reset
