#include <nitro/types.h>
#include "w56/vec.h"

s64 func_020cdf58(fx32 x);
s64 func_020cdef0(fx32 x);
void func_020cc6a8(fx32 *m);
void func_020cc6e8(fx32 *m, fx32 s, fx32 c);
void func_020cc704(fx32 *m, fx32 s, fx32 c);
void func_020cc720(fx32 *m, fx32 s, fx32 c);

#define W56_COS(a) ((fx32)(func_020cdf58(a) >> 20))
#define W56_SIN(a) ((fx32)(func_020cdef0(a) >> 20))

#pragma thumb on
void func_02049e34(void *self, fx32 *m, W56Vec *a) {
    fx32 sx, sy, sz, cx, cy, cz, t, u;
    if (((a->x | a->y) | a->z) == 0) {
        func_020cc6a8(m);
        return;
    }
    if ((a->x | a->y) == 0) {
        cz = W56_COS(a->z);
        sz = W56_SIN(a->z);
        func_020cc720(m, sz, cz);
        return;
    }
    if ((a->x | a->z) == 0) {
        cy = W56_COS(a->y);
        sy = W56_SIN(a->y);
        func_020cc704(m, sy, cy);
        return;
    }
    if ((a->y | a->z) == 0) {
        cx = W56_COS(a->x);
        sx = W56_SIN(a->x);
        func_020cc6e8(m, sx, cx);
        return;
    }
    sx = W56_SIN(a->x);
    sy = W56_SIN(a->y);
    sz = W56_SIN(a->z);
    cx = W56_COS(a->x);
    cy = W56_COS(a->y);
    cz = W56_COS(a->z);
    m[0] = (cy * cz) >> 12;
    m[1] = (cy * sz) >> 12;
    m[2] = -sy;
    t = (sx * sy) >> 12;
    m[3] = (t * cz - cx * sz) >> 12;
    m[4] = (t * sz + cx * cz) >> 12;
    m[5] = (sx * cy) >> 12;
    u = (cx * sy) >> 12;
    m[6] = (u * cz + sx * sz) >> 12;
    m[7] = (u * sz - sx * cz) >> 12;
    m[8] = (cx * cy) >> 12;
}
#pragma thumb reset
