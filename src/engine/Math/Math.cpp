// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Math/Math.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

static inline fx32 FxMul_01ffe95c(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800LL) >> 12);
}

static inline void Scale_01ffe95c(s32 *o, const VecFx32 *v, fx32 s)
{
    fx32 rz = FxMul_01ffe95c(v->z, s);
    fx32 ry = FxMul_01ffe95c(v->y, s);
    fx32 rx = FxMul_01ffe95c(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Add_01ffe95c(s32 *o, const VecFx32 *a, const VecFx32 *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

void Mtx33_Lerp(const Mtx_01ffe95c *a, const Mtx_01ffe95c *b, fx32 t, Mtx_01ffe95c *out)
{
    VecFx32 x;
    VecFx32 y;
    VecFx32 z;
    fx32 s = 0x1000 - t;
    {
        VecFx32 p;
        VecFx32 q;
        Scale_01ffe95c((s32 *)&q, &b->r[0], t);
        Scale_01ffe95c((s32 *)&p, &a->r[0], s);
        Add_01ffe95c((s32 *)&x, &p, &q);
    }
    VEC_Normalize(&x, &x);
    {
        VecFx32 p;
        VecFx32 q;
        Scale_01ffe95c((s32 *)&q, &b->r[1], t);
        Scale_01ffe95c((s32 *)&p, &a->r[1], s);
        Add_01ffe95c((s32 *)&y, &p, &q);
    }
    VEC_Normalize(&y, &y);
    VEC_CrossProduct(&x, &y, &z);
    VEC_Normalize(&z, &z);
    VEC_CrossProduct(&z, &x, &y);
    VEC_Normalize(&y, &y);
    out->r[0].x = x.x;
    out->r[0].y = x.y;
    out->r[0].z = x.z;
    out->r[1].x = y.x;
    out->r[1].y = y.y;
    out->r[1].z = y.z;
    out->r[2].x = z.x;
    out->r[2].y = z.y;
    out->r[2].z = z.z;
}

void Mtx33_Mul(const Mtx33_01ffeb98 *a, const Mtx33_01ffeb98 *b, Mtx33_01ffeb98 *ab)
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

