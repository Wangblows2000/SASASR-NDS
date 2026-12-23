#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_mtx44.h"
#include "libs/NitroSDK/fx/fx_cp.h"

// asm: MTX-style identity: stmia block stores C never emits

asm void MTX_Identity44_(void *m) {
    mov r2, #0x1000
    mov r3, #0
    stmia r0!, {r2, r3}
    mov r1, #0
    stmia r0!, {r1, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r3}
    stmia r0!, {r1, r2}
    bx lr
}

#define DOT4(c0, c1, c2, c3) \
    (fx32)(((s64)x * (c0) + (s64)y * (c1) + (s64)z * (c2) + (s64)w * (c3)) >> 12)

void MTX_Concat44(const Mtx44 *a, const Mtx44 *b, Mtx44 *ab)
{
    Mtx44 tmp;
    Mtx44 *d;
    fx32 x, y, z, w;
    fx32 p, q, r, s;

    if (ab == b) {
        d = &tmp;
    } else {
        d = ab;
    }

    x = a->m[0];
    y = a->m[1];
    z = a->m[2];
    w = a->m[3];
    d->m[0] = DOT4(b->m[0], b->m[4], b->m[8], b->m[12]);
    d->m[1] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[3] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);
    p = b->m[2];
    q = b->m[6];
    r = b->m[10];
    s = b->m[14];
    d->m[2] = DOT4(p, q, r, s);

    x = a->m[4];
    y = a->m[5];
    z = a->m[6];
    w = a->m[7];
    d->m[6] = DOT4(p, q, r, s);
    d->m[5] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[7] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);
    p = b->m[0];
    q = b->m[4];
    r = b->m[8];
    s = b->m[12];
    d->m[4] = DOT4(p, q, r, s);

    x = a->m[8];
    y = a->m[9];
    z = a->m[10];
    w = a->m[11];
    d->m[8] = DOT4(p, q, r, s);
    d->m[9] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[11] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);
    p = b->m[2];
    q = b->m[6];
    r = b->m[10];
    s = b->m[14];
    d->m[10] = DOT4(p, q, r, s);

    x = a->m[12];
    y = a->m[13];
    z = a->m[14];
    w = a->m[15];
    d->m[14] = DOT4(p, q, r, s);
    d->m[13] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[12] = DOT4(b->m[0], b->m[4], b->m[8], b->m[12]);
    d->m[15] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);

    if (d == &tmp) {
        *ab = tmp;
    }
}

static inline void DivStart_020cd588(fx32 numer, fx32 denom)
{
    *(u64 *)0x04000290 = (u64)numer << 32;
    *(u64 *)0x04000298 = (u32)denom;
}

void MTX_PerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW, Mtx44_020cd588 *mtx)
{
    fx32 cot;
    s64 t;

    cot = ((fx32 (*)(fx32, fx32))FX_Div)(fovyCos, fovySin);
    DivStart_020cd588(0x1000, n - f);
    if (scaleW != 0x1000) {
        cot = cot * scaleW / 0x1000;
    }
    mtx->m[1] = 0;
    mtx->m[2] = 0;
    mtx->m[3] = 0;
    mtx->m[4] = 0;
    mtx->m[5] = cot;
    mtx->m[6] = 0;
    mtx->m[7] = 0;
    mtx->m[8] = 0;
    mtx->m[9] = 0;
    mtx->m[11] = -scaleW;
    mtx->m[12] = 0;
    mtx->m[13] = 0;
    mtx->m[15] = 0;
    t = FX_GetDivResultFx64c();
    DivStart_020cd588(cot, aspect);
    if (scaleW != 0x1000) {
        t = t * scaleW / 0x1000;
    }
    mtx->m[10] = (fx32)((t * (f + n) + 0x80000000LL) >> 32);
    mtx->m[14] = (fx32)((t * (fx32)(((s64)(n << 1) * f + 0x800) >> 12) + 0x80000000LL) >> 32);
    mtx->m[0] = FX_GetDivResult();
}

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

