#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_02037b40;

fx32 func_020cd8e8(fx32 a, fx32 b);

static inline void VecSub_02037b40(const Vec_02037b40 *a, const Vec_02037b40 *b, Vec_02037b40 *o)
{
    fx32 x = a->x - b->x;
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    ((fx32 *)o)[0] = x;
    ((fx32 *)o)[1] = y;
    ((fx32 *)o)[2] = z;
}

static inline fx32 Clamp_02037b40(s64 v)
{
    v = (v + 0x800) >> 12;
    if (v > 0x7fffffffLL) v = 0x7fffffffLL;
    if (v < -0x80000000LL) v = -0x80000000LL;
    return (fx32)v;
}
static inline fx32 Dot_02037b40(const Vec_02037b40 *a, const Vec_02037b40 *b)
{
    return Clamp_02037b40((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z);
}

BOOL func_02037b40(const Vec_02037b40 *p, fx32 r, const Vec_02037b40 *s0, const Vec_02037b40 *s1, fx32 r2)
{
    Vec_02037b40 d0;
    Vec_02037b40 d1;
    Vec_02037b40 d2;
    fx32 dist;
    fx32 len;
    fx32 dot;
    fx32 rr;

    VecSub_02037b40(p, s0, &d0);
    dist = Dot_02037b40(&d0, &d0);
    if (dist < 0x10000000) {
        VecSub_02037b40(s1, s0, &d1);
        len = Dot_02037b40(&d1, &d1);
        dot = Dot_02037b40(&d0, &d1);
        if (dot > 0) {
            if (dot >= len) {
                VecSub_02037b40(p, s1, &d2);
                dist = Dot_02037b40(&d2, &d2);
            } else {
                dist -= (fx32)(((s64)dot * func_020cd8e8(dot, len) + 0x800) >> 12);
            }
        }
        rr = r + r2;
        if (dist <= (fx32)(((s64)rr * rr + 0x800) >> 12)) {
            return TRUE;
        }
    }
    return FALSE;
}
