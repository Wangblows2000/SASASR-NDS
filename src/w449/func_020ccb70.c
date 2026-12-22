#include <nitro/types.h>

typedef struct {
    fx32 _00, _01, _02;
    fx32 _10, _11, _12;
    fx32 _20, _21, _22;
} Mtx33_020ccb70;

#define DOT3(a, b, c, d, e, f) ((fx32)(((s64)(a) * (b) + (s64)(c) * (d) + (s64)(e) * (f)) >> 12))

void func_020ccb70(const Mtx33_020ccb70 *a, const Mtx33_020ccb70 *b, Mtx33_020ccb70 *dst)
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
