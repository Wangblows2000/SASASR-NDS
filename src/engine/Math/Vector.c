#include <nitro/types.h>
#include "engine/Math/Vector.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

static inline void VecSub_02037b40(const VecFx32 *a, const VecFx32 *b, VecFx32 *o)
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
static inline fx32 Dot_02037b40(const VecFx32 *a, const VecFx32 *b)
{
    return Clamp_02037b40((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z);
}

BOOL Segment_IntersectsSphere(const VecFx32 *p, fx32 r, const VecFx32 *s0, const VecFx32 *s1, fx32 r2)
{
    VecFx32 d0;
    VecFx32 d1;
    VecFx32 d2;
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
                dist -= (fx32)(((s64)dot * ((fx32 (*)(fx32, fx32))FX_Div)(dot, len) + 0x800) >> 12);
            }
        }
        rr = r + r2;
        if (dist <= (fx32)(((s64)rr * rr + 0x800) >> 12)) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline void VecSub_02037e04(const VecFx32 *a, const VecFx32 *b, VecFx32 *o)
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
fx32 Line_GetDistance(const VecFx32 *p, VecFx32 *s0, VecFx32 *s1)
{
    VecFx32 cross;
    VecFx32 dir;
    VecFx32 rel;
    VecFx32 dir2;
    fx32 len;

    VecSub_02037e04(s0, p, &rel);
    VecSub_02037e04(s1, s0, &dir);
    VEC_CrossProduct(&dir, &rel, &cross);
    VecSub_02037e04(s1, s0, &dir2);
    len = VEC_Mag(&dir2);
    return ((fx32 (*)(fx32, fx32))FX_Div)(VEC_Mag(&cross), len);
}

static inline fx32 Mul_02037eb0(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

static inline void Sub_02037eb0(s32 *d, const VecFx32 *a, const VecFx32 *b)
{
    d[2] = a->z - b->z;
    d[1] = a->y - b->y;
    d[0] = a->x - b->x;
}

/* dot(a - b, c - b) / |c - b|^2 in the xz plane */
fx32 Segment_GetParamXZ(const VecFx32 *a, const VecFx32 *b, const VecFx32 *c)
{
    VecFx32 d1;
    VecFx32 d2;

    Sub_02037eb0((s32 *)&d1, a, b);
    Sub_02037eb0((s32 *)&d2, c, b);
    return ((fx32 (*)(fx32, fx32))FX_Div)(Mul_02037eb0(d1.x, d2.x) + Mul_02037eb0(d1.z, d2.z),
                         Mul_02037eb0(d2.x, d2.x) + Mul_02037eb0(d2.z, d2.z));
}

