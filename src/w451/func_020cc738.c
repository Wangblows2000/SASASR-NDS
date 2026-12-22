#include <nitro/types.h>

/* 3x3 rotation matrix about a unit axis (sin/cos given). */

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} Vec_020cc738;

typedef struct {
    fx32 m[9];
} Mtx33_020cc738;

static inline fx32 MulQ24_020cc738(fx32 a, s64 b) {
    return (fx32)((a * b) >> 24);
}

static inline fx32 FxMul_020cc738(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b) >> 12);
}

void func_020cc738(Mtx33_020cc738 *mtx, const Vec_020cc738 *vec, fx32 sinVal, fx32 cosVal)
{
    fx32 t;
    fx32 x;
    fx32 y;
    fx32 z;
    fx32 xx;
    fx32 yy;
    fx32 zz;
    fx32 xy;
    fx32 xz;
    fx32 yz;
    fx32 sx;
    fx32 sy;
    fx32 sz;
    s64 tx;
    s64 ty;

    t = 0x1000 - cosVal;
    x = vec->x;
    y = vec->y;
    z = vec->z;
    xx = MulQ24_020cc738(t, (s64)x * x);
    yy = MulQ24_020cc738(t, (s64)y * y);
    zz = MulQ24_020cc738(t, (s64)z * z);
    ty = (s64)t * y;
    mtx->m[0] = xx + cosVal;
    mtx->m[4] = yy + cosVal;
    mtx->m[8] = zz + cosVal;
    sz = FxMul_020cc738(sinVal, z);
    tx = (s64)t * x;
    xy = MulQ24_020cc738(y, tx);
    yz = MulQ24_020cc738(z, ty);
    mtx->m[1] = xy + sz;
    xz = MulQ24_020cc738(z, tx);
    sy = FxMul_020cc738(sinVal, y);
    sx = FxMul_020cc738(sinVal, x);
    mtx->m[3] = xy - sz;
    mtx->m[2] = xz - sy;
    mtx->m[5] = yz + sx;
    mtx->m[7] = yz - sx;
    mtx->m[6] = xz + sy;
}
