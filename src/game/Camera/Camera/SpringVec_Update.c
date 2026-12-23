#include <nitro/types.h>

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkVec_020118d0;

typedef struct {
    UnkVec_020118d0 pos;
    UnkVec_020118d0 vel;
} UnkBody_020118d0;

static inline fx32 Mul_020118d0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSet_020118d0(UnkVec_020118d0 *v, fx32 x, fx32 y, fx32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void VecSub_020118d0(const UnkVec_020118d0 *a, const UnkVec_020118d0 *b, UnkVec_020118d0 *out)
{
    VecSet_020118d0(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void VecAdd_020118d0(const UnkVec_020118d0 *a, const UnkVec_020118d0 *b, UnkVec_020118d0 *out)
{
    VecSet_020118d0(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void VecScale_020118d0(const UnkVec_020118d0 *a, fx32 s, UnkVec_020118d0 *out)
{
    VecSet_020118d0(out, Mul_020118d0(a->x, s), Mul_020118d0(a->y, s), Mul_020118d0(a->z, s));
}

static inline void VecScale2_020118d0(const UnkVec_020118d0 *a, fx32 s, UnkVec_020118d0 *out)
{
    out->x = Mul_020118d0(a->x, s);
    out->y = Mul_020118d0(a->y, s);
    out->z = Mul_020118d0(a->z, s);
}

static inline void VecAdd2_020118d0(const UnkVec_020118d0 *a, const UnkVec_020118d0 *b, UnkVec_020118d0 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void VecCopy_020118d0(const UnkVec_020118d0 *a, UnkVec_020118d0 *b)
{
    b->x = a->x;
    b->y = a->y;
    b->z = a->z;
}

#pragma thumb on

void SpringVec_Update(UnkBody_020118d0 *o, const UnkVec_020118d0 *tgt, const fx32 *k, fx32 *damp)
{
    UnkVec_020118d0 d;
    UnkVec_020118d0 c;
    UnkVec_020118d0 b;
    UnkVec_020118d0 a;
    fx32 dm;

    VecSub_020118d0(tgt, &o->pos, (UnkVec_020118d0 *)&d);
    VecScale_020118d0((UnkVec_020118d0 *)&d, *k, (UnkVec_020118d0 *)&a);
    VecScale_020118d0(&o->vel, 0x1000 - *k, (UnkVec_020118d0 *)&b);
    VecAdd_020118d0((UnkVec_020118d0 *)&b, (UnkVec_020118d0 *)&a, (UnkVec_020118d0 *)&c);
    VecCopy_020118d0((UnkVec_020118d0 *)&c, &o->vel);
    dm = *damp;
    VecScale2_020118d0(&o->vel, dm, &o->vel);
    VecAdd2_020118d0(&o->pos, &o->vel, &o->pos);
}

#pragma thumb reset
