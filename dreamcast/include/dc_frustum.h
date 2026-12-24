/* The planes of RenderList_Draw in floating point. Most of the objects are far from every plane, and for them the
 * rounded distances are enough to decide; the others and the depth use the original function. */
#pragma once
#include <dc/fmath.h>

typedef struct { float plane[5][4], error; } DcFrustum;

static inline void DcFrustum_Set(DcFrustum *f, const s32 *planes)
{
    float most = 0.0f;
    for (int i = 0; i < 5; i++, planes += 4) {
        for (int k = 0; k < 3; k++) f->plane[i][k] = (float)planes[k] * (1.0f / 4096.0f);
        f->plane[i][3] = (float)planes[3];
        if (__builtin_fabsf(f->plane[i][3]) > most) most = __builtin_fabsf(f->plane[i][3]);
    }
    f->error = most * (1.0f / 262144.0f) + 8.0f;
}

/* -1: outside, 1: inside, 0: too near to a plane to tell. The normals have the length 1 and a float has 24 bits:
 * a margin of 1/2^18 of the largest number is many times the error of the sum. */
static inline int DcFrustum_Test(const DcFrustum *f, const s32 *pos, s32 radius)
{
    float x = (float)pos[0], y = (float)pos[1], z = (float)pos[2], r = (float)radius;
    float error = f->error + (__builtin_fabsf(x) + __builtin_fabsf(y) + __builtin_fabsf(z) + r) * (1.0f / 262144.0f);
    int inside = 1;
    for (int i = 4; i >= 0; i--) {
        const float *p = f->plane[i];
        float d = fipr(p[0], p[1], p[2], p[3], x, y, z, 1.0f) + r;
        if (d < -error) return -1;
        if (d < error) inside = 0;
    }
    return inside;
}
