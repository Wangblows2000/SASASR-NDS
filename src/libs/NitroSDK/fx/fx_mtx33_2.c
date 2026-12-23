#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/mi/mi_memory.h"

// asm: thumb rotation-matrix fill with hand-picked registers (zero in r3), C reorders stores

#pragma thumb on

asm void MTX_RotY33_(fx32 *m, fx32 s, fx32 c) {
    str r2, [r0]
    str r2, [r0, #0x20]
    mov r3, #0
    str r3, [r0, #4]
    str r3, [r0, #0xc]
    str r3, [r0, #0x14]
    str r3, [r0, #0x1c]
    neg r2, r1
    mov r3, #1
    lsl r3, r3, #0xc
    str r1, [r0, #0x18]
    str r2, [r0, #8]
    str r3, [r0, #0x10]
    bx lr
}

#pragma thumb reset

// asm: thumb rotation-matrix fill with stmia r0! block stores C never emits

#pragma thumb on

asm void MTX_RotZ33_(fx32 *m, fx32 s, fx32 c) {
    stmia r0!, {r2}
    mov r3, #0
    stmia r0!, {r1, r3}
    neg r1, r1
    stmia r0!, {r1, r2}
    mov r1, #1
    lsl r1, r1, #0xc
    str r3, [r0]
    str r3, [r0, #4]
    str r3, [r0, #8]
    str r1, [r0, #0xc]
    bx lr
}

#pragma thumb reset

/* 3x3 rotation matrix about a unit axis (sin/cos given). */

static inline fx32 MulQ24_020cc738(fx32 a, s64 b) {
    return (fx32)((a * b) >> 24);
}

static inline fx32 FxMul_020cc738(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b) >> 12);
}

void MTX_RotAxis33(Mtx33_020cc738 *mtx, const VecFx32 *vec, fx32 sinVal, fx32 cosVal)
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

#define RND_020cc88c(v) ((fx32)(((v) + 0x800) >> 12))
#define TRN_020cc88c(v) ((fx32)((v) >> 12))

s32 MTX_Inverse33(const Mtx33_020cc88c *src, Mtx33_020cc88c *dst)
{
    Mtx33_020cc88c tmp;
    Mtx33_020cc88c *out;
    fx32 c0;
    fx32 c1;
    fx32 c2;
    fx32 det;
    fx32 inv;
    fx32 t1, t2, t4, t5;

    out = (src == dst) ? &tmp : dst;
    c1 = RND_020cc88c((s64)src->m[4] * src->m[8] - (s64)src->m[5] * src->m[7]);
    c0 = RND_020cc88c((s64)src->m[3] * src->m[8] - (s64)src->m[5] * src->m[6]);
    c2 = RND_020cc88c((s64)src->m[3] * src->m[7] - (s64)src->m[4] * src->m[6]);
    det = RND_020cc88c((s64)src->m[0] * c1 - (s64)src->m[1] * c0 + (s64)src->m[2] * c2);
    if (det == 0) {
        return -1;
    }
    FX_InvAsync(det);
    t1 = TRN_020cc88c((s64)src->m[1] * src->m[8] - (s64)src->m[7] * src->m[2]);
    t2 = TRN_020cc88c((s64)src->m[1] * src->m[5] - (s64)src->m[4] * src->m[2]);
    t4 = TRN_020cc88c((s64)src->m[0] * src->m[8] - (s64)src->m[6] * src->m[2]);
    t5 = TRN_020cc88c((s64)src->m[0] * src->m[5] - (s64)src->m[3] * src->m[2]);
    inv = FX_GetDivResult();
    out->m[0] = TRN_020cc88c((s64)inv * c1);
    out->m[1] = -TRN_020cc88c((s64)inv * t1);
    out->m[2] = TRN_020cc88c((s64)inv * t2);
    out->m[3] = -TRN_020cc88c((s64)inv * c0);
    out->m[4] = TRN_020cc88c((s64)inv * t4);
    out->m[5] = -TRN_020cc88c((s64)inv * t5);
    out->m[6] = TRN_020cc88c((s64)inv * c2);
    out->m[7] = -TRN_020cc88c((s64)inv * TRN_020cc88c((s64)src->m[0] * src->m[7] - (s64)src->m[6] * src->m[1]));
    out->m[8] = TRN_020cc88c((s64)inv * TRN_020cc88c((s64)src->m[0] * src->m[4] - (s64)src->m[3] * src->m[1]));
    if (out == &tmp) {
        MI_Copy36B(&tmp, dst);
    }
    return 0;
}

#define DOT3(a, b, c, d, e, f) ((fx32)(((s64)(a) * (b) + (s64)(c) * (d) + (s64)(e) * (f)) >> 12))

void MTX_Concat33(const Mtx33_020ccb70 *a, const Mtx33_020ccb70 *b, Mtx33_020ccb70 *dst)
{
    Mtx33_020ccb70 tmp;
    Mtx33_020ccb70 *out;
    fx32 x, y, z;
    fx32 u, v, w;

    if (dst == b) {
        out = &tmp;
    } else {
        out = dst;
    }

    x = a->_00;
    y = a->_01;
    z = a->_02;
    out->_00 = DOT3(x, b->_00, y, b->_10, z, b->_20);
    out->_01 = DOT3(x, b->_01, y, b->_11, z, b->_21);
    u = b->_02;
    v = b->_12;
    w = b->_22;
    out->_02 = DOT3(x, u, y, v, z, w);
    x = a->_10;
    y = a->_11;
    z = a->_12;
    out->_12 = DOT3(x, u, y, v, z, w);
    out->_11 = DOT3(x, b->_01, y, b->_11, z, b->_21);
    u = b->_00;
    v = b->_10;
    w = b->_20;
    out->_10 = DOT3(x, u, y, v, z, w);
    x = a->_20;
    y = a->_21;
    z = a->_22;
    out->_20 = DOT3(x, u, y, v, z, w);
    out->_21 = DOT3(x, b->_01, y, b->_11, z, b->_21);
    out->_22 = DOT3(x, b->_02, y, b->_12, z, b->_22);
    if (out == &tmp) {
        *dst = tmp;
    }
}

void MTX_MultVec33(const VecFx32 *v, const fx32 *m, VecFx32 *out) {
    fx32 x = v->x;
    fx32 y = v->y;
    fx32 z = v->z;
    out->x = (fx32)(((s64)x * m[0] + (s64)y * m[3] + (s64)z * m[6]) >> 12);
    out->y = (fx32)(((s64)x * m[1] + (s64)y * m[4] + (s64)z * m[7]) >> 12);
    out->z = (fx32)(((s64)x * m[2] + (s64)y * m[5] + (s64)z * m[8]) >> 12);
}

