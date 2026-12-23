#include <nitro/types.h>

typedef struct {
    fx32 x, y, z, w;
} UnkQuat_02037814;

fx32 FX_Mul(fx32 a, fx32 b);

#pragma thumb on
static inline fx32 Double_02037814(fx32 a)
{
    a += a;
    return a;
}

/* unit quaternion -> 3x3 rotation matrix */
void Quat_ToMtx33(const UnkQuat_02037814 *q, fx32 *m)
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
#pragma thumb reset
