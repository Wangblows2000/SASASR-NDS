#include <nitro/types.h>
typedef struct { fx32 m[12]; } Mtx43;
void func_020ccddc(const Mtx43 *a, const Mtx43 *b, Mtx43 *ab) {
    Mtx43 tmp;
    Mtx43 *d;
    fx32 x, y, z;
    fx32 p, q, r;
    if (ab == b) d = &tmp; else d = ab;
    x = a->m[0]; y = a->m[1]; z = a->m[2];
    d->m[0] = (fx32)(((s64)x * b->m[0] + (s64)y * b->m[3] + (s64)z * b->m[6]) >> 12);
    d->m[1] = (fx32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    p = b->m[2]; q = b->m[5]; r = b->m[8];
    d->m[2] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    x = a->m[3]; y = a->m[4]; z = a->m[5];
    d->m[5] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    d->m[4] = (fx32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    p = b->m[0]; q = b->m[3]; r = b->m[6];
    d->m[3] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    x = a->m[6]; y = a->m[7]; z = a->m[8];
    d->m[6] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    d->m[7] = (fx32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    p = b->m[2]; q = b->m[5]; r = b->m[8];
    d->m[8] = (fx32)(((s64)x * p + (s64)y * q + (s64)z * r) >> 12);
    x = a->m[9]; y = a->m[10]; z = a->m[11];
    d->m[11] = (fx32)((((s64)x * p + (s64)y * q + (s64)z * r) >> 12) + b->m[11]);
    d->m[10] = (fx32)((((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12) + b->m[10]);
    d->m[9] = (fx32)((((s64)x * b->m[0] + (s64)y * b->m[3] + (s64)z * b->m[6]) >> 12) + b->m[9]);
    if (d == &tmp) *ab = tmp;
}
