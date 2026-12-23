#include <nitro/types.h>
#include "engine/Model/Model.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"

static inline fx32 Mul_GetBounds(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }

static inline void VecAdd(const VecFx32 *a, const VecFx32 *b, VecFx32 *c) {
    c->x = a->x + b->x;
    c->y = a->y + b->y;
    c->z = a->z + b->z;
}

static inline void VecScale(const VecFx32 *a, fx32 s, VecFx32 *c) {
    c->x = Mul_GetBounds(a->x, s);
    c->y = Mul_GetBounds(a->y, s);
    c->z = Mul_GetBounds(a->z, s);
}

/* The array access keeps the vector in memory; field stores would let it go into registers. */
static inline void VecSet(fx32 *v, fx32 x, fx32 y, fx32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VecCopy(VecFx32 *d, const VecFx32 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Transforms a local sphere (pos, radius) to world space. */
BOOL Model_GetBounds(UnkStruct_01ffedd4 *o, VecFx32 *out, fx32 *outRadius, u32 *outF44) {
    if (!o->enabled) {
        return FALSE;
    }
    *outF44 = o->f44;
    if (o->useRot) {
        if (!o->useScale) {
            MTX_MultVec33(&o->pos, o->rot, out);
            VecAdd(out, o->trans, out);
            *outRadius = o->radius;
            return TRUE;
        } else {
            MTX_MultVec33(&o->pos, o->rot, out);
            VecScale(out, *o->scale, out);
            VecAdd(out, o->trans, out);
            *outRadius = Mul_GetBounds(o->radius, *o->scale);
            return TRUE;
        }
    } else {
        if (!o->useScale) {
            VEC_Add((u8 *)&o->pos, (u8 *)o->trans, (u8 *)out);
            *outRadius = o->radius;
            return TRUE;
        } else {
            VecFx32 scaled;
            fx32 s = *o->scale;
            VecSet((fx32 *)&scaled, Mul_GetBounds(o->pos.x, s), Mul_GetBounds(o->pos.y, s), Mul_GetBounds(o->pos.z, s));
            VecCopy(out, &scaled);
            VecAdd(out, o->trans, out);
            *outRadius = Mul_GetBounds(o->radius, *o->scale);
            return TRUE;
        }
    }
}
