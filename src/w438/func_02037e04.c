#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} UnkVec_02037e04;

void func_020cdb08(const UnkVec_02037e04 *a, const UnkVec_02037e04 *b, UnkVec_02037e04 *out);
fx32 func_020cdb88(const UnkVec_02037e04 *v);
fx32 func_020cd8e8(fx32 n, fx32 d);

static inline void VecSub_02037e04(const UnkVec_02037e04 *a, const UnkVec_02037e04 *b, UnkVec_02037e04 *o)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

/* distance from point p to the line s0-s1: |(s1 - s0) x (s0 - p)| / |s1 - s0|.
 * const on p only: it decides the load order of the first subtraction. */
fx32 func_02037e04(const UnkVec_02037e04 *p, UnkVec_02037e04 *s0, UnkVec_02037e04 *s1)
{
    UnkVec_02037e04 cross;
    UnkVec_02037e04 dir;
    UnkVec_02037e04 rel;
    UnkVec_02037e04 dir2;
    fx32 len;

    VecSub_02037e04(s0, p, &rel);
    VecSub_02037e04(s1, s0, &dir);
    func_020cdb08(&dir, &rel, &cross);
    VecSub_02037e04(s1, s0, &dir2);
    len = func_020cdb88(&dir2);
    return func_020cd8e8(func_020cdb88(&cross), len);
}
