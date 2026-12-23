#include <nitro/types.h>

typedef struct {
    fx32 m[16];
} Mtx44_020cd6d4;

void FX_InvAsync(fx32 x);
s64 FX_GetDivResultFx64c(void);

static inline void DivStart_020cd6d4(fx32 x)
{
    *(volatile u64 *)0x04000290 = (u64)0x1000 << 32;
    *(volatile u64 *)0x04000298 = (u32)x;
}

static inline fx32 Mul_020cd6d4(s64 a, fx32 b)
{
    return (fx32)((a * b + 0x80000000LL) >> 32);
}

void MTX_OrthoW(fx32 a, fx32 b, fx32 c, fx32 d, fx32 e, fx32 f, fx32 w, Mtx44_020cd6d4 *mtx)
{
    s64 inv1;
    s64 inv2;
    s64 inv3;

    FX_InvAsync(d - c);
    mtx->m[1] = 0;
    mtx->m[2] = 0;
    mtx->m[3] = 0;
    mtx->m[4] = 0;
    mtx->m[6] = 0;
    mtx->m[7] = 0;
    mtx->m[8] = 0;
    mtx->m[9] = 0;
    mtx->m[11] = 0;
    mtx->m[15] = w;
    inv1 = FX_GetDivResultFx64c();
    DivStart_020cd6d4(a - b);
    if (w != 0x1000) {
        inv1 = inv1 * w / 0x1000;
    }
    mtx->m[0] = (fx32)(((inv1 << 13) + 0x80000000LL) >> 32);
    inv2 = FX_GetDivResultFx64c();
    DivStart_020cd6d4(e - f);
    if (w != 0x1000) {
        inv2 = inv2 * w / 0x1000;
    }
    mtx->m[5] = (fx32)(((inv2 << 13) + 0x80000000LL) >> 32);
    inv3 = FX_GetDivResultFx64c();
    if (w != 0x1000) {
        inv3 = inv3 * w / 0x1000;
    }
    mtx->m[10] = (fx32)(((inv3 << 13) + 0x80000000LL) >> 32);
    mtx->m[12] = Mul_020cd6d4(inv1, -(d + c));
    mtx->m[13] = Mul_020cd6d4(inv2, -(a + b));
    mtx->m[14] = Mul_020cd6d4(inv3, f + e);
}
