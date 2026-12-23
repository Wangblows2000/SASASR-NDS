#include <nitro/types.h>
#include "engine/Math/Quaternion.h"
#include "engine/types.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_sincos.h"
#include "libs/NitroSDK/fx/fx_vec.h"

#define REG_DIVCNT      (*(volatile u16 *)DSREG(0x04000280))
#define REG_DIV_NUMER   (*(volatile s64 *)DSREG(0x04000290))
#define REG_DIV_DENOM   (*(volatile s64 *)DSREG(0x04000298))
s64 dc_div_result(void); /* dreamcast/platform/fxmath.c */
u32 dc_sqrt_result(void);
#define REG_DIV_RESULT  dc_div_result()
#define REG_SQRTCNT     (*(volatile u16 *)DSREG(0x040002b0))
#define REG_SQRT_RESULT ((s32)dc_sqrt_result())
#define REG_SQRT_PARAM  (*(volatile s64 *)DSREG(0x040002b8))

#pragma thumb on

void Quat_Normalize(s32 *q)
{
    u64 sum;
    s32 root;
    u64 scale;

    sum = (u64)(s64)q[0] * (u64)(s64)q[0];
    sum += (u64)(s64)q[1] * (u64)(s64)q[1];
    sum += (u64)(s64)q[2] * (u64)(s64)q[2];
    sum += (u64)(s64)q[3] * (u64)(s64)q[3];
    REG_DIVCNT = 2;
    REG_DIV_NUMER = 0x0100000000000000LL;
    REG_DIV_DENOM = sum;
    REG_SQRTCNT = 1;
    REG_SQRT_PARAM = sum << 2;
    while (REG_SQRTCNT & 0x8000) {
    }
    root = REG_SQRT_RESULT;
    while (REG_DIVCNT & 0x8000) {
    }
    scale = (u64)REG_DIV_RESULT * (u64)(s64)root;
    q[0] = (s32)((s64)(scale * (u64)(s64)q[0] + 0x100000000000ULL) >> 45);
    q[1] = (s32)((s64)(scale * (u64)(s64)q[1] + 0x100000000000ULL) >> 45);
    q[2] = (s32)((s64)(scale * (u64)(s64)q[2] + 0x100000000000ULL) >> 45);
    q[3] = (s32)((s64)(scale * (u64)(s64)q[3] + 0x100000000000ULL) >> 45);
}

#pragma thumb reset

#define DIVCNT_02037684   (*(volatile u16 *)DSREG(0x04000280))
#define NUMER_02037684    (*(volatile u64 *)DSREG(0x04000290))
#define DENOM_02037684    (*(volatile u64 *)DSREG(0x04000298))
#define RESULT_02037684   dc_div_result()

static inline fx32 Add_02037684(fx32 x, fx32 y)
{
    return x + y;
}

#pragma thumb on

void Quat_Slerp(Quat *a, const Quat *b, const fx32 *t)
{
    VecFx32 v;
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
    d = Add_02037684(VEC_DotProduct((VecFx32 *)a, &v), d);
    if (d < ((s32 *)&sQuatConstants)[2]) {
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

static inline fx32 Double_02037814(fx32 a)
{
    a += a;
    return a;
}

/* unit quaternion -> 3x3 rotation matrix */
void Quat_ToMtx33(const Quat *q, fx32 *m)
{
    fx32 x = q->x;
    fx32 y = q->y;
    fx32 z = q->z;
    fx32 xx = FX_Mul(x, Double_02037814(x));
    fx32 xy = FX_Mul(q->x, Double_02037814(y));
    fx32 xz = FX_Mul(q->x, Double_02037814(z));
    fx32 yy = FX_Mul(y, Double_02037814(y));
    fx32 yz = FX_Mul(y, Double_02037814(z));
    fx32 zz = FX_Mul(z, Double_02037814(z));
    fx32 wx = FX_Mul(q->w, Double_02037814(x));
    fx32 wy = FX_Mul(q->w, Double_02037814(y));
    fx32 wz = FX_Mul(q->w, Double_02037814(z));

    m[0] = 0x1000 - (yy + zz);
    m[1] = xy + wz;
    m[2] = xz - wy;
    m[3] = xy - wz;
    m[4] = 0x1000 - (xx + zz);
    m[5] = yz + wx;
    m[6] = xz + wy;
    m[7] = yz - wx;
    m[8] = 0x1000 - (xx + yy);
}

void Quat_FromMtx33(Quat *q, const Mtx33_020378cc *m)
{
    fx32 s;

    if (m->_00 + 0x1000 + m->_11 + m->_22 > ((fx32 *)&sQuatConstants)[3]) {
        s = FX_Sqrt(m->_00 + 0x1000 + m->_11 + m->_22);
        q->w = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->x = FX_Mul(s, m->_12 - m->_21);
        q->y = FX_Mul(s, m->_20 - m->_02);
        q->z = FX_Mul(s, m->_01 - m->_10);
    } else if (m->_00 > m->_11 && m->_00 > m->_22) {
        s = FX_Sqrt(m->_00 + 0x1000 - m->_11 - m->_22);
        q->x = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->y = FX_Mul(s, m->_10 + m->_01);
        q->z = FX_Mul(s, m->_02 + m->_20);
        q->w = FX_Mul(s, m->_21 - m->_12);
    } else if (m->_11 > m->_22) {
        s = FX_Sqrt(m->_11 + 0x1000 - m->_00 - m->_22);
        q->y = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->x = FX_Mul(s, m->_10 + m->_01);
        q->z = FX_Mul(s, m->_21 + m->_12);
        q->w = FX_Mul(s, m->_02 - m->_20);
    } else {
        s = FX_Sqrt(m->_22 + 0x1000 - m->_00 - m->_11);
        q->z = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->x = FX_Mul(s, m->_02 + m->_20);
        q->y = FX_Mul(s, m->_21 + m->_12);
        q->w = FX_Mul(s, m->_01 - m->_10);
    }
    Quat_Normalize((s32 *)q);
}

static inline fx32 clamp_02037a20(fx32 v)
{
    if (v < -0x1000) {
        v = -0x1000;
    }
    if (v >= 0x1000) {
        v = 0xfff;
    }
    return v;
}

void Quat_Pack(u16 *out, Quat *q)
{
    fx32 x = clamp_02037a20(q->x);
    fx32 y = clamp_02037a20(q->y);
    fx32 z = clamp_02037a20(q->z);
    fx32 w = clamp_02037a20(q->w) >> 1;
    out[0] = ((x >> 1) & 0xfff) | ((w << 4) & 0xf000);
    out[1] = ((y >> 1) & 0xfff) | ((w << 8) & 0xf000);
    out[2] = ((z >> 1) & 0xfff) | ((w << 12) & 0xf000);
}

static inline s32 Conv_02037ab0(u32 x) {
    s32 v = x << 1;
    if (v >= 0x1000) {
        v -= 0x2000;
    }
    if (v == 0xfff) {
        v++;
    }
    return v;
}

void Quat_Unpack(s32 *out, const u16 *in) {
    s32 a = Conv_02037ab0(in[0] & 0xfff);
    s32 b = Conv_02037ab0(in[1] & 0xfff);
    s32 c = Conv_02037ab0(in[2] & 0xfff);
    s32 d = Conv_02037ab0((in[2] >> 12 & 0xf) | ((in[0] >> 4 & 0xf00) | (in[1] >> 8 & 0xf0)));
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}

#pragma thumb reset

