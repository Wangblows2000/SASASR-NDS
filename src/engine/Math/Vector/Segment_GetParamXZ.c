#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} VecFx32_02037eb0;

fx32 FX_Div(fx32 numer, fx32 denom);

static inline fx32 Mul_02037eb0(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

static inline void Sub_02037eb0(s32 *d, const VecFx32_02037eb0 *a, const VecFx32_02037eb0 *b)
{
    d[2] = a->z - b->z;
    d[1] = a->y - b->y;
    d[0] = a->x - b->x;
}

/* dot(a - b, c - b) / |c - b|^2 in the xz plane */
fx32 Segment_GetParamXZ(const VecFx32_02037eb0 *a, const VecFx32_02037eb0 *b, const VecFx32_02037eb0 *c)
{
    VecFx32_02037eb0 d1;
    VecFx32_02037eb0 d2;

    Sub_02037eb0((s32 *)&d1, a, b);
    Sub_02037eb0((s32 *)&d2, c, b);
    return FX_Div(Mul_02037eb0(d1.x, d2.x) + Mul_02037eb0(d1.z, d2.z),
                         Mul_02037eb0(d2.x, d2.x) + Mul_02037eb0(d2.z, d2.z));
}
