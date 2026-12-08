#include <nitro/types.h>

typedef struct { s32 m[3][3]; } Mtx33_01ffeb98;

void func_01ffeb98(const Mtx33_01ffeb98 *a, const Mtx33_01ffeb98 *b, Mtx33_01ffeb98 *ab)
{
    Mtx33_01ffeb98 tmp;
    Mtx33_01ffeb98 *d;
    s32 x, y, z;
    s32 bx, by, bz;

    if (ab == b) {
        d = &tmp;
    } else {
        d = ab;
    }

    x = a->m[0][0];
    y = a->m[0][1];
    z = a->m[0][2];
    d->m[0][0] = (x * b->m[0][0] + y * b->m[1][0] + z * b->m[2][0]) >> 12;
    d->m[0][1] = (x * b->m[0][1] + y * b->m[1][1] + z * b->m[2][1]) >> 12;
    bx = b->m[0][2];
    by = b->m[1][2];
    bz = b->m[2][2];
    d->m[0][2] = (x * bx + y * by + z * bz) >> 12;

    x = a->m[1][0];
    y = a->m[1][1];
    z = a->m[1][2];
    d->m[1][2] = (x * bx + y * by + z * bz) >> 12;
    d->m[1][1] = (x * b->m[0][1] + y * b->m[1][1] + z * b->m[2][1]) >> 12;
    bx = b->m[0][0];
    by = b->m[1][0];
    bz = b->m[2][0];
    d->m[1][0] = (x * bx + y * by + z * bz) >> 12;

    x = a->m[2][0];
    y = a->m[2][1];
    z = a->m[2][2];
    d->m[2][0] = (x * bx + y * by + z * bz) >> 12;
    d->m[2][1] = (x * b->m[0][1] + y * b->m[1][1] + z * b->m[2][1]) >> 12;
    d->m[2][2] = (x * b->m[0][2] + y * b->m[1][2] + z * b->m[2][2]) >> 12;

    if (d == &tmp) {
        *ab = tmp;
    }
}
