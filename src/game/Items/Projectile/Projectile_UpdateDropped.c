// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

static inline fx32 FxMul_0201e234(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

typedef struct { s16 v[3]; } SVec_0201e234;

struct Vec_0201e234 {
    fx32 x, y, z;
    Vec_0201e234() {}
    Vec_0201e234(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201e234(const SVec_0201e234 &s) : x(s.v[0]), y(s.v[1]), z(s.v[2]) {}
    Vec_0201e234 operator*(fx32 s) const
    {
        return Vec_0201e234(FxMul_0201e234(x, s), FxMul_0201e234(y, s), FxMul_0201e234(z, s));
    }
    Vec_0201e234 operator+(const Vec_0201e234 &o) const
    {
        return Vec_0201e234(x + o.x, y + o.y, z + o.z);
    }
    Vec_0201e234 &operator+=(const Vec_0201e234 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

typedef struct {
    fx32 m[3][3];
} Mtx_0201e234;

typedef struct {
    u8 pad0[0xc];
    SVec_0201e234 p0;
    SVec_0201e234 p1;
    u8 pad18[0x20 - 0x18];
} Ent_0201e234;

typedef struct {
    u8 pad0[4];
    Vec_0201e234 f4;
    u8 pad10[0xd8 - 0x10];
    Mtx_0201e234 fd8;
} Obj50_0201e234;

typedef struct {
    u8 pad0[4];
    Vec_0201e234 f4;
    Mtx_0201e234 f10;
    Vec_0201e234 f34;
    u8 pad40[0x50 - 0x40];
    Obj50_0201e234 *f50;
    u8 pad54[0x84 - 0x54];
    fx32 f84;
    u8 pad88[0x94 - 0x88];
    s32 f94;
    s32 f98;
    s32 f9c;
    s32 fa0;
    u8 pada4[0xbc - 0xa4];
    Vec_0201e234 fbc;
    u8 padc8[0xd8 - 0xc8];
    s32 fd8;
} UnkStruct_0201e234;

typedef struct {
    u8 pad[0x3c];
    fx32 f3c;
    fx32 f40;
    fx32 f44;
} Data_0201e234;

extern "C" {
extern u8 *gTrack;
extern Data_0201e234 sProjectileTuning;
void VEC_CrossProduct(const Vec_0201e234 *a, const Vec_0201e234 *b, Vec_0201e234 *out);
fx32 FX_Mul(fx32 a, fx32 b);
void Projectile_UpdateDropped(UnkStruct_0201e234 *o);
}

#pragma thumb on

static inline void Scale_0201e234(s32 *out, const Vec_0201e234 *v, fx32 s)
{
    fx32 z = FxMul_0201e234(v->z, s);
    fx32 y = FxMul_0201e234(v->y, s);
    fx32 x = FxMul_0201e234(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201e234(s32 *out, const Vec_0201e234 *a, const Vec_0201e234 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void MakeMtx_0201e234(s32 *out, const Vec_0201e234 *a, const Vec_0201e234 *b, const Vec_0201e234 *c)
{
    out[0] = a->x;
    out[1] = a->y;
    out[2] = a->z;
    out[3] = b->x;
    out[4] = b->y;
    out[5] = b->z;
    out[6] = c->x;
    out[7] = c->y;
    out[8] = c->z;
}

static inline void Load_0201e234(s32 *out, const SVec_0201e234 *s)
{
    out[0] = s->v[0];
    out[1] = s->v[1];
    out[2] = s->v[2];
}

static inline Ent_0201e234 *GetEnt_0201e234(s32 idx)
{
    return &(**(Ent_0201e234 ***)(gTrack + 0x2658))[idx];
}

void Projectile_UpdateDropped(UnkStruct_0201e234 *o)
{
    if (o->fd8 > 0) {
        o->fd8--;
        o->f94 = 0x78;
        if (o->fa0 == 15) {
            Vec_0201e234 c;
            Vec_0201e234 a;
            Vec_0201e234 b;
            Mtx_0201e234 m;
            Vec_0201e234 n;
            Vec_0201e234 d;
            Scale_0201e234((s32 *)&d, &o->fbc, sProjectileTuning.f44);
            Add_0201e234((s32 *)&n, &o->f50->f4, &d);
            o->f4 = n;
            {
                u8 *t = gTrack;
                Load_0201e234((s32 *)&a, &(**(Ent_0201e234 ***)(t + 0x2658))[o->f9c].p0);
                Load_0201e234((s32 *)&b, &(**(Ent_0201e234 ***)(t + 0x2658))[o->f9c].p1);
            }
            VEC_CrossProduct(&b, &a, &c);
            MakeMtx_0201e234((s32 *)&m, &b, &a, &c);
            o->f10 = m;
        } else {
            Vec_0201e234 n;
            Vec_0201e234 d;
            Scale_0201e234((s32 *)&d, &o->fbc, sProjectileTuning.f40);
            Add_0201e234((s32 *)&n, &o->f50->f4, &d);
            o->f4 = n;
            o->f10 = o->f50->fd8;
        }
    } else {
        Vec_0201e234 d;
        Scale_0201e234((s32 *)&d, &o->fbc, o->f84);
        o->f4.x += d.x;
        o->f4.y += d.y;
        o->f4.z += d.z;
        o->f84 = FX_Mul(o->f84, 0xe66);
    }
    if (o->f98 <= 15) {
        Vec_0201e234 d;
        Vec_0201e234 *q = &o->f34;
        Scale_0201e234((s32 *)&d, q, sProjectileTuning.f3c);
        o->f34 = d;
    }
}
#pragma thumb reset
