#include <nitro/types.h>

extern s16 FX_SinCosTable_[]; // interleaved sin/cos table, 4096 steps

static inline s16 Sin(u16 a) { return FX_SinCosTable_[(a >> 4) * 2]; }
static inline s16 Cos(u16 a) { return FX_SinCosTable_[(a >> 4) * 2 + 1]; }

// Builds a 3x3 fx32 rotation matrix from three u16 angles; x and z are negated.
void Mtx33_FromEuler(s32 *m, u16 x, u16 y, u16 z)
{
    s32 sinX, cosX, sinY, cosY, sinZ, cosZ;
    s32 cs, ss;

    x = -x;
    z = -z;
    cosX = Cos(x);
    sinX = Sin(x);
    cosY = Cos(y);
    sinY = Sin(y);
    cosZ = Cos(z);
    sinZ = Sin(z);

    cs = (cosX * sinY) >> 12;
    ss = (sinX * sinY) >> 12;
    m[0] = (cosY * cosZ) >> 12;
    m[1] = (-cosY * sinZ) >> 12;
    m[2] = -sinY;
    m[3] = (-ss * cosZ + cosX * sinZ) >> 12;
    m[4] = (ss * sinZ + cosX * cosZ) >> 12;
    m[5] = (-sinX * cosY) >> 12;
    m[6] = (cs * cosZ + sinX * sinZ) >> 12;
    m[7] = (-cs * sinZ + sinX * cosZ) >> 12;
    m[8] = (cosX * cosY) >> 12;
}
