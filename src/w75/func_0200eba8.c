// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

static inline fx32 FxMul_0200eba8(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0200eba8 {
    fx32 x, y, z;
};

typedef struct {
    u8 pad0[0xc];
    s16 n[3];
    u8 pad12[0x20 - 0x12];
} Tri_0200eba8;

typedef struct {
    Tri_0200eba8 *tris;
} TriTbl_0200eba8;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_0200eba8 *f2658;
} World_0200eba8;

typedef struct {
    Vec_0200eba8 pos;
    s32 fc;
    Vec_0200eba8 nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_0200eba8;

typedef struct {
    u32 w[9];
} Blk_0200eba8;

typedef struct {
    u8 pad0[4];
    fx32 f4;
    fx32 f8;
} Param_0200eba8;

struct UnkStruct_0200eba8 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38(s32 a);

    Vec_0200eba8 pos;
    Blk_0200eba8 f10;
    u8 pad34[0x58 - 0x34];
    Vec_0200eba8 f58;
    Vec_0200eba8 f64;
};

extern "C" {
extern World_0200eba8 *data_027e0070;
extern Param_0200eba8 data_02103db4;
extern Blk_0200eba8 data_020ec77c;
s32 func_020339e8(World_0200eba8 *w, Vec_0200eba8 *pos);
BOOL func_01ffe080(World_0200eba8 *w, Vec_0200eba8 *start, Vec_0200eba8 *dir, s32 a, Hit_0200eba8 *hit, fx32 len);
void func_0200f108(UnkStruct_0200eba8 *self, s32 a);
void func_0200eba8(UnkStruct_0200eba8 *self);
}

#pragma thumb on

static inline void Scale_0200eba8(s32 *out, const Vec_0200eba8 *v, fx32 s)
{
    fx32 z = FxMul_0200eba8(v->z, s);
    fx32 y = FxMul_0200eba8(v->y, s);
    fx32 x = FxMul_0200eba8(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0200eba8(s32 *out, const Vec_0200eba8 *a, const Vec_0200eba8 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void FromS16_0200eba8(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline void Neg2_0200eba8(s32 *out, const Vec_0200eba8 *v)
{
    out[0] = -v->x;
    out[1] = -v->y;
    out[2] = -v->z;
}

void func_0200eba8(UnkStruct_0200eba8 *self)
{
    World_0200eba8 **wp = &data_027e0070;
    Vec_0200eba8 dir;
    Vec_0200eba8 start;
    Hit_0200eba8 hit;
    Vec_0200eba8 n;
    Vec_0200eba8 t;
    Vec_0200eba8 s1;
    Vec_0200eba8 s2;
    Tri_0200eba8 *tri;
    s32 idx;

    idx = func_020339e8(*wp, &self->pos);
    tri = &(*wp)->f2658->tris[idx];
    {
        const s16 *p = tri->n;
        FromS16_0200eba8((s32 *)&n, p);
    }
    Neg2_0200eba8((s32 *)&dir, &n);
    Sub_0200eba8((s32 *)&t, &self->pos, &dir);
    start = t;
    if (!func_01ffe080(*wp, &start, &dir, 1, &hit, 0x3c000)) {
        goto fail;
    }
    func_0200f108(self, hit.f20);
    start = hit.pos;
    Scale_0200eba8((s32 *)&s1, &hit.nrm, data_02103db4.f8);
    start.x += s1.x;
    start.y += s1.y;
    start.z += s1.z;
    self->pos = start;
    self->f58 = start;
    Scale_0200eba8((s32 *)&s2, &hit.nrm, data_02103db4.f4);
    self->f64 = s2;
    self->f10 = data_020ec77c;
    return;
fail:
    self->v38(0);
}

#pragma thumb reset
