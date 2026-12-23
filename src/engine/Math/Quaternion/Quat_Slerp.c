#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_02037684;
typedef struct { fx32 x, y, z, w; } Quat_02037684;

#define DIVCNT_02037684   (*(volatile u16 *)0x04000280)
#define NUMER_02037684    (*(volatile u64 *)0x04000290)
#define DENOM_02037684    (*(volatile u64 *)0x04000298)
#define RESULT_02037684   (*(volatile s64 *)0x040002a0)

extern s32 sQuatConstants[];

fx32 FX_Mul(fx32 a, fx32 b);
fx32 VEC_DotProduct(const Vec_02037684 *a, const Vec_02037684 *b);
u32 FX_AcosIdx(fx32 x);
s64 FX_SinFx64c(fx32 x);

static inline fx32 Add_02037684(fx32 x, fx32 y)
{
    return x + y;
}

#pragma thumb on

void Quat_Slerp(Quat_02037684 *a, const Quat_02037684 *b, const fx32 *t)
{
    Vec_02037684 v;
    fx32 k1, k2;
    fx32 d;
    BOOL neg = FALSE;
    fx32 theta;
    fx32 s1, s2;
    s64 inv;

    d = FX_Mul(a->w, b->w);
    v.x = b->x;
    v.y = b->y;
    v.z = b->z;
    d = Add_02037684(VEC_DotProduct((Vec_02037684 *)a, &v), d);
    if (d < sQuatConstants[2]) {
        d = -d;
        neg = TRUE;
    }
    if (0x1000 - d > 4) {
        theta = (fx32)(((u64)FX_AcosIdx(d) * 0x6487fULL + 0x80000) >> 20);
        {
            s64 s = FX_SinFx64c(theta);
            DIVCNT_02037684 = 2;
            NUMER_02037684 = (u64)0x1000 << 32;
            DENOM_02037684 = s;
        }
        s1 = (fx32)(FX_SinFx64c(FX_Mul(theta, 0x1000 - *t)) >> 2);
        s2 = (fx32)(FX_SinFx64c(FX_Mul(*t, theta)) >> 2);
        while (DIVCNT_02037684 & 0x8000) {
        }
        inv = RESULT_02037684 >> 2;
        k1 = (fx32)(((u64)inv * (u64)(s64)s1 + 0x8000000) >> 28);
        k2 = (fx32)(((u64)inv * (u64)(s64)s2 + 0x8000000) >> 28);
    } else {
        k2 = *t;
        k1 = 0x1000 - k2;
    }
    if (neg) {
        k2 = -k2;
    }
    a->x = Add_02037684(FX_Mul(a->x, k1), FX_Mul(b->x, k2));
    a->y = Add_02037684(FX_Mul(a->y, k1), FX_Mul(b->y, k2));
    a->z = Add_02037684(FX_Mul(a->z, k1), FX_Mul(b->z, k2));
    a->w = Add_02037684(FX_Mul(a->w, k1), FX_Mul(b->w, k2));
}

#pragma thumb reset
