/* Fixed-point functions that used the 64-bit divider and square root unit of the original CPU.
 * Every result is bit-exact with that unit. Divisions run on the SH-4 "div1" step instruction and
 * square roots start from the FPU estimate and are corrected with integers, so there is no
 * double precision and no call to the generic 64-bit division. */
#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/fx/fx_mtx44.h"
#include "game/types.h"

#define FX_ONE 0x1000

u64 dc_udiv64(u64 n, u64 d);
s64 dc_div64_32(s64 n, s32 d);
s64 dc_div64_64(s64 n, s64 d);
u32 dc_sqrt64(u64 x);
s64 dc_div_result(void);
u32 dc_sqrt_result(void);

/* --- building blocks ------------------------------------------------------------------------- */

/* Written out (no .rept) because the compiler estimates the size from the number of lines. */
#define DIV1  "rotcl %1\n\tdiv1 %2, %0\n\t"
#define DIV8  DIV1 DIV1 DIV1 DIV1 DIV1 DIV1 DIV1 DIV1

/* (hi:lo) / d for hi < d. The remainder goes to *rem. */
static __attribute__((noinline)) u32 div_step(u32 hi, u32 lo, u32 d, u32 *rem)
{
#ifdef __sh__
    __asm__("div0u\n\t" DIV8 DIV8 DIV8 DIV8 "rotcl %1\n\t" : "+r"(hi), "+r"(lo) : "r"(d) : "t");
    if (!(lo & 1)) { /* the last step went below zero */
        hi += d;
    }
    *rem = hi;
    return lo;
#else
    u64 n = ((u64)hi << 32) | lo;
    *rem = (u32)(n % d);
    return (u32)(n / d);
#endif
}

static inline u64 udiv64_32(u64 n, u32 d, u32 *rem)
{
    u32 hi = (u32)(n >> 32);
    u32 q = 0;
    if (hi >= d) {
        q = div_step(0, hi, d, &hi);
    }
    return ((u64)q << 32) | div_step(hi, (u32)n, d, rem);
}

/* close enough for a first estimate; avoids the unsigned conversion helper */
static inline float approx_u32(u32 v)
{
    return (float)(s32)(v >> 1) * 2.0f;
}

static inline float approx_u64(u64 v)
{
    s32 hi = (s32)(v >> 32);
    /* small upper words must be exact: sqrt starts its corrections from this value */
    return (hi >= 0 ? (float)hi : approx_u32((u32)hi)) * 4294967296.0f + approx_u32((u32)v);
}

static inline float root_f(float v)
{
#ifdef __sh__
    __asm__("fsqrt %0" : "+f"(v)); /* never negative, so no errno handling */
    return v;
#else
    return __builtin_sqrtf(v);
#endif
}

static u64 udiv64_64(u64 n, u64 d)
{
    u32 shift, q, dh, rem;
    u64 p;

    if ((d >> 32) == 0) {
        return udiv64_32(n, (u32)d, &rem);
    }
    /* Divide by the top 32 bits of the normalised divisor: at most two too large. */
    shift = 32 - __builtin_clz((u32)(d >> 32));
    dh = shift == 32 ? (u32)(d >> 32) : (u32)(d >> shift);
    q = div_step(0, (u32)(n >> 32), dh, &rem);
    if (q != 0) {
        q = (u32)((udiv64_32(n, dh, &rem) >> 1) >> (shift - 1));
    } else {
        q = (div_step(rem, (u32)n, dh, &rem) >> 1) >> (shift - 1);
    }
    p = (u64)(u32)d * q;
    while (q != 0 && ((p >> 32) + (d >> 32) * q > (n >> 32) ||
                      ((p >> 32) + (d >> 32) * q == (n >> 32) && (u32)p > (u32)n))) {
        q--;
        p = (u64)(u32)d * q;
    }
    return q;
}

u64 dc_udiv64(u64 n, u64 d)
{
    return udiv64_64(n, d);
}

/* --- divider modes ----------------------------------------------------------------------------- */

/* 64 / 32 bits, signed. Division by zero gives -1, or +1 for a negative numerator. */
s64 dc_div64_32(s64 n, s32 d)
{
    u32 rem;
    u64 q;
    if (d == 0) {
        return n < 0 ? 1 : -1;
    }
    q = udiv64_32(n < 0 ? 0 - (u64)n : (u64)n, d < 0 ? 0u - (u32)d : (u32)d, &rem);
    return (s64)((n < 0) != (d < 0) ? 0 - q : q);
}

s64 dc_div64_64(s64 n, s64 d)
{
    u64 q;
    if (d == 0) {
        return n < 0 ? 1 : -1;
    }
    q = udiv64_64(n < 0 ? 0 - (u64)n : (u64)n, d < 0 ? 0 - (u64)d : (u64)d);
    return (s64)((n < 0) != (d < 0) ? 0 - q : q);
}

/* floor(sqrt(x)) */
u32 dc_sqrt64(u64 x)
{
    float f;
    u32 r;

    if ((x >> 32) == 0) {
        r = (u32)(s32)root_f(approx_u32((u32)x));
    } else {
        s32 rem, step;
        f = root_f(approx_u64(x));
        r = f >= 4294967040.0f ? 0xffffff00u : (u32)(s32)(f * 0.5f) << 1;
        /* one Newton step; the difference fits in 48 bits */
        rem = (s32)((s64)(x - (u64)r * r) >> 16);
        step = (s32)((float)rem * 32768.0f / approx_u32(r));
        r = step > 0 && (u32)step > ~r ? 0xffffffffu : r + (u32)step;
    }
    while ((u64)r * r > x) {
        r--;
    }
    while (r != 0xffffffffu && (u64)(r + 1) * (r + 1) <= x) {
        r++;
    }
    return r;
}

/* Game code that programs the unit itself writes mode and operands to the register memory and
 * reads the result through these two. */
s64 dc_div_result(void)
{
    u32 mode = *(vu16 *)DSREG(0x04000280) & 3;
    vu32 *op = (vu32 *)DSREG(0x04000290);
    vu32 *res = (vu32 *)DSREG(0x040002a0);
    s64 n, d, q, r;

    n = mode == 0 ? (s64)(s32)op[0] : (s64)(((u64)op[1] << 32) | op[0]);
    d = mode == 2 ? (s64)(((u64)op[3] << 32) | op[2]) : (s64)(s32)op[2];
    q = mode == 2 ? dc_div64_64(n, d) : dc_div64_32(n, (s32)d);
    r = d == 0 ? n : n - (s64)((u64)q * (u64)d);
    if (mode == 0 && d == 0) {
        q ^= (s64)0xffffffff00000000ULL; /* 32-bit mode inverts the upper word here */
    }
    res[0] = (u32)q;
    res[1] = (u32)((u64)q >> 32);
    res[2] = (u32)r;
    res[3] = (u32)((u64)r >> 32);
    return q;
}

u32 dc_sqrt_result(void)
{
    vu32 *op = (vu32 *)DSREG(0x040002b8);
    u32 r = dc_sqrt64(*(vu16 *)DSREG(0x040002b0) & 1 ? ((u64)op[1] << 32) | op[0] : (u64)op[0]);
    *(vu32 *)DSREG(0x040002b4) = r;
    return r;
}

/* --- FX_* ------------------------------------------------------------------------------------------ */

static s64 sQuotient; /* result of the last FX_DivAsync or FX_InvAsync */
static u32 sRoot;     /* result of the last FX_SqrtAsync */

/* numer / denom with 32 fraction bits */
static inline s64 div_fx64c(fx32 numer, fx32 denom)
{
    return dc_div64_32((s64)((u64)(u32)numer << 32), denom);
}

static inline fx32 fx64c_to_fx32(s64 v)
{
    return (fx32)((v + 0x80000) >> 20);
}

fx32 FX_Div(fx32 numer, fx32 denom)
{
    return fx64c_to_fx32(div_fx64c(numer, denom));
}

fx32 FX_Inv(fx32 x)
{
    return fx64c_to_fx32(div_fx64c(FX_ONE, x));
}

s64 FX_InvFx64c(fx32 x)
{
    return div_fx64c(FX_ONE, x);
}

fx32 FX_Sqrt(fx32 x)
{
    return x > 0 ? (fx32)((dc_sqrt64((u64)x << 32) + 0x200) >> 10) : 0;
}

fx32 FX_InvSqrt(fx32 x)
{
    u64 inv;
    if (x <= 0) {
        return 0;
    }
    inv = (u64)div_fx64c(FX_ONE, x);
    return (fx32)((s64)(inv * dc_sqrt64((u64)x << 32) + 0x20000000000ULL) >> 42);
}

void FX_DivAsync(fx32 numer, fx32 denom)
{
    sQuotient = div_fx64c(numer, denom);
}

void FX_InvAsync(fx32 x)
{
    sQuotient = div_fx64c(FX_ONE, x);
}

void FX_SqrtAsync(fx32 x)
{
    sRoot = x > 0 ? dc_sqrt64((u64)x << 32) : 0;
}

fx32 FX_GetDivResult(void)
{
    return fx64c_to_fx32(sQuotient);
}

u64 FX_GetDivResultFx64c(void)
{
    return (u64)sQuotient;
}

fx32 FX_GetSqrtResult(void)
{
    return (fx32)((sRoot + 0x200) >> 10);
}

s32 FX_DivS32(s32 numer, s32 denom)
{
    if (denom == 0) {
        return numer < 0 ? 1 : -1;
    }
    return denom == -1 ? (s32)(0u - (u32)numer) : numer / denom;
}

s32 FX_ModS32(s32 numer, s32 denom)
{
    if (denom == 0) {
        return numer;
    }
    return denom == -1 ? 0 : numer % denom;
}

/* --- vectors ------------------------------------------------------------------------------------------ */

void VEC_Add(u8 *p0, u8 *p1, u8 *p2)
{
    const VecFx32 *a = (const VecFx32 *)p0;
    const VecFx32 *b = (const VecFx32 *)p1;
    VecFx32 *out = (VecFx32 *)p2;
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b)
{
    return (fx32)(((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z + 0x800) >> 12);
}

void VEC_CrossProduct(const VecFx32 *a, const VecFx32 *b, VecFx32 *out)
{
    fx32 ax = a->x, ay = a->y, az = a->z;
    fx32 bx = b->x, by = b->y, bz = b->z;
    out->x = (fx32)(((s64)ay * bz - (s64)az * by + 0x800) >> 12);
    out->y = (fx32)(((s64)az * bx - (s64)ax * bz + 0x800) >> 12);
    out->z = (fx32)(((s64)ax * by - (s64)ay * bx + 0x800) >> 12);
}

static inline u64 square_sum(fx32 x, fx32 y, fx32 z)
{
    return (u64)((s64)x * x) + (u64)((s64)y * y) + (u64)((s64)z * z);
}

static inline fx32 length_of(u64 sq)
{
    /* one extra bit for the rounding */
    return ((s32)dc_sqrt64(sq << 2) + 1) >> 1;
}

fx32 VEC_Mag(const VecFx32 *v)
{
    return length_of(square_sum(v->x, v->y, v->z));
}

fx32 VEC_Distance(const VecFx32 *a, const VecFx32 *b)
{
    return length_of(square_sum(a->x - b->x, a->y - b->y, a->z - b->z));
}

void VEC_Normalize(const VecFx32 *src, VecFx32 *dst)
{
    fx32 x = src->x, y = src->y, z = src->z;
    u64 sq = square_sum(x, y, z);
    s32 root = (s32)dc_sqrt64(sq << 2);
    u64 scale = (u64)dc_div64_64((s64)1 << 56, (s64)sq) * (u64)(s64)root;
    dst->x = (fx32)((s64)(scale * (u64)(s64)x + ((u64)1 << 44)) >> 45);
    dst->y = (fx32)((s64)(scale * (u64)(s64)y + ((u64)1 << 44)) >> 45);
    dst->z = (fx32)((s64)(scale * (u64)(s64)z + ((u64)1 << 44)) >> 45);
}

/* --- 4x4 matrices ---------------------------------------------------------------------------------------- */

void MTX_Identity44_(void *m)
{
    fx32 *p = m;
    s32 i;
    for (i = 0; i < 16; i++) {
        p[i] = 0;
    }
    p[0] = p[5] = p[10] = p[15] = FX_ONE;
}

void MTX_Concat44(const Mtx44 *a, const Mtx44 *b, Mtx44 *ab)
{
    Mtx44 tmp;
    Mtx44 *d = ab == b ? &tmp : ab;
    const fx32 *r = a->m;
    s32 i, j;

    for (i = 0; i < 16; i += 4) {
        /* the row is read first: ab may be a */
        fx32 x = r[i], y = r[i + 1], z = r[i + 2], w = r[i + 3];
        for (j = 0; j < 4; j++) {
            d->m[i + j] = (fx32)(((s64)x * b->m[j] + (s64)y * b->m[4 + j] + (s64)z * b->m[8 + j] +
                                  (s64)w * b->m[12 + j]) >> 12);
        }
    }
    if (d == &tmp) {
        *ab = tmp;
    }
}

/* v * w / 1.0, truncated toward zero as the original does */
static inline s64 scale_w(s64 v, fx32 w)
{
    return w != FX_ONE ? (s64)((u64)v * (u64)(s64)w) / FX_ONE : v;
}

static inline fx32 round32(u64 v)
{
    return (fx32)((s64)(v + 0x80000000ULL) >> 32);
}

void MTX_PerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW,
                      Mtx44_020cd588 *mtx)
{
    fx32 *m = mtx->m;
    fx32 cot = FX_Div(fovyCos, fovySin);
    s64 depth = scale_w(div_fx64c(FX_ONE, n - f), scaleW);
    s32 i;

    if (scaleW != FX_ONE) {
        cot = (fx32)((u32)cot * (u32)scaleW) / FX_ONE;
    }
    for (i = 0; i < 16; i++) {
        m[i] = 0;
    }
    m[0] = FX_Div(cot, aspect);
    m[5] = cot;
    m[10] = round32((u64)depth * (u64)(s64)(f + n));
    m[11] = -scaleW;
    m[14] = round32((u64)depth * (u64)(s64)(fx32)(((s64)(n << 1) * f + 0x800) >> 12));
}

void MTX_OrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, Mtx44_020cd6d4 *mtx)
{
    fx32 *m = mtx->m;
    s64 invW = scale_w(div_fx64c(FX_ONE, r - l), scaleW);
    s64 invH = scale_w(div_fx64c(FX_ONE, t - b), scaleW);
    s64 invD = scale_w(div_fx64c(FX_ONE, n - f), scaleW);
    s32 i;

    for (i = 0; i < 16; i++) {
        m[i] = 0;
    }
    m[0] = round32((u64)invW << 13);
    m[5] = round32((u64)invH << 13);
    m[10] = round32((u64)invD << 13);
    m[12] = round32((u64)invW * (u64)(s64)-(r + l));
    m[13] = round32((u64)invH * (u64)(s64)-(t + b));
    m[14] = round32((u64)invD * (u64)(s64)(f + n));
    m[15] = scaleW;
}
