#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_02037684;
typedef struct { fx32 x, y, z, w; } Quat_02037684;

#define DIVCNT_02037684   (*(volatile u16 *)0x04000280)
#define NUMER_02037684    (*(volatile u64 *)0x04000290)
#define DENOM_02037684    (*(volatile u64 *)0x04000298)
#define RESULT_02037684   (*(volatile s64 *)0x040002a0)

extern s32 data_02107b24[];

fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cdacc(const Vec_02037684 *a, const Vec_02037684 *b);
u32 func_020ce1dc(fx32 x);
s64 func_020cdef0(fx32 x);

static inline fx32 Add_02037684(fx32 x, fx32 y)
{
    return x + y;
}

#pragma thumb on

void func_02037684(Quat_02037684 *a, const Quat_02037684 *b, const fx32 *t)
{
    Vec_02037684 v;
    fx32 k1, k2;
    fx32 d;
    BOOL neg = FALSE;
    fx32 theta;
    fx32 s1, s2;
    s64 inv;

    d = func_020ce1a4(a->w, b->w);
    v.x = b->x;
    v.y = b->y;
    v.z = b->z;
    d = Add_02037684(func_020cdacc((Vec_02037684 *)a, &v), d);
    if (d < data_02107b24[2]) {
        d = -d;
        neg = TRUE;
    }
    if (0x1000 - d > 4) {
        theta = (fx32)(((u64)func_020ce1dc(d) * 0x6487fULL + 0x80000) >> 20);
        {
            s64 s = func_020cdef0(theta);
            DIVCNT_02037684 = 2;
            NUMER_02037684 = (u64)0x1000 << 32;
            DENOM_02037684 = s;
        }
        s1 = (fx32)(func_020cdef0(func_020ce1a4(theta, 0x1000 - *t)) >> 2);
        s2 = (fx32)(func_020cdef0(func_020ce1a4(*t, theta)) >> 2);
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
    a->x = Add_02037684(func_020ce1a4(a->x, k1), func_020ce1a4(b->x, k2));
    a->y = Add_02037684(func_020ce1a4(a->y, k1), func_020ce1a4(b->y, k2));
    a->z = Add_02037684(func_020ce1a4(a->z, k1), func_020ce1a4(b->z, k2));
    a->w = Add_02037684(func_020ce1a4(a->w, k1), func_020ce1a4(b->w, k2));
}

#pragma thumb reset
