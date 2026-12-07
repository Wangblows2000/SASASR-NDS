#include <nitro/types.h>

typedef struct { fx32 x, y, z, w; } Quat_02037a20;

#pragma thumb on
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

void func_02037a20(u16 *out, Quat_02037a20 *q)
{
    fx32 x = clamp_02037a20(q->x);
    fx32 y = clamp_02037a20(q->y);
    fx32 z = clamp_02037a20(q->z);
    fx32 w = clamp_02037a20(q->w) >> 1;
    out[0] = ((x >> 1) & 0xfff) | ((w << 4) & 0xf000);
    out[1] = ((y >> 1) & 0xfff) | ((w << 8) & 0xf000);
    out[2] = ((z >> 1) & 0xfff) | ((w << 12) & 0xf000);
}
#pragma thumb reset
