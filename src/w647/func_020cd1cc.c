#include <nitro/types.h>

typedef struct { fx32 m[16]; } Mtx44;

#define DOT4(c0, c1, c2, c3) \
    (fx32)(((s64)x * (c0) + (s64)y * (c1) + (s64)z * (c2) + (s64)w * (c3)) >> 12)

void func_020cd1cc(const Mtx44 *a, const Mtx44 *b, Mtx44 *ab)
{
    Mtx44 tmp;
    Mtx44 *d;
    fx32 x, y, z, w;
    fx32 p, q, r, s;

    if (ab == b) {
        d = &tmp;
    } else {
        d = ab;
    }

    x = a->m[0];
    y = a->m[1];
    z = a->m[2];
    w = a->m[3];
    d->m[0] = DOT4(b->m[0], b->m[4], b->m[8], b->m[12]);
    d->m[1] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[3] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);
    p = b->m[2];
    q = b->m[6];
    r = b->m[10];
    s = b->m[14];
    d->m[2] = DOT4(p, q, r, s);

    x = a->m[4];
    y = a->m[5];
    z = a->m[6];
    w = a->m[7];
    d->m[6] = DOT4(p, q, r, s);
    d->m[5] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[7] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);
    p = b->m[0];
    q = b->m[4];
    r = b->m[8];
    s = b->m[12];
    d->m[4] = DOT4(p, q, r, s);

    x = a->m[8];
    y = a->m[9];
    z = a->m[10];
    w = a->m[11];
    d->m[8] = DOT4(p, q, r, s);
    d->m[9] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[11] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);
    p = b->m[2];
    q = b->m[6];
    r = b->m[10];
    s = b->m[14];
    d->m[10] = DOT4(p, q, r, s);

    x = a->m[12];
    y = a->m[13];
    z = a->m[14];
    w = a->m[15];
    d->m[14] = DOT4(p, q, r, s);
    d->m[13] = DOT4(b->m[1], b->m[5], b->m[9], b->m[13]);
    d->m[12] = DOT4(b->m[0], b->m[4], b->m[8], b->m[12]);
    d->m[15] = DOT4(b->m[3], b->m[7], b->m[11], b->m[15]);

    if (d == &tmp) {
        *ab = tmp;
    }
}
