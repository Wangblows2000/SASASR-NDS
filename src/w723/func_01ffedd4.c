#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} UnkVec_01ffedd4;

typedef struct {
    u8 pad0[0x20];
    UnkVec_01ffedd4 *trans;   /* 0x20 */
    fx32 *rot;                /* 0x24 */
    fx32 *scale;              /* 0x28 */
    u8 pad2c[3];
    u8 enabled;               /* 0x2f */
    fx32 radius;              /* 0x30 */
    UnkVec_01ffedd4 pos;      /* 0x34 */
    u8 useRot;                /* 0x40 */
    u8 useScale;              /* 0x41 */
    u8 pad42[2];
    u32 f44;                  /* 0x44 */
} UnkStruct_01ffedd4;

void func_020ccd04(const UnkVec_01ffedd4 *v, const fx32 *m, UnkVec_01ffedd4 *out);
void func_020cdaac(const UnkVec_01ffedd4 *a, const UnkVec_01ffedd4 *b, UnkVec_01ffedd4 *out);

static inline fx32 FX_Mul(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }

static inline void VecAdd(const UnkVec_01ffedd4 *a, const UnkVec_01ffedd4 *b, UnkVec_01ffedd4 *c) {
    c->x = a->x + b->x;
    c->y = a->y + b->y;
    c->z = a->z + b->z;
}

static inline void VecScale(const UnkVec_01ffedd4 *a, fx32 s, UnkVec_01ffedd4 *c) {
    c->x = FX_Mul(a->x, s);
    c->y = FX_Mul(a->y, s);
    c->z = FX_Mul(a->z, s);
}

/* The array access keeps the vector in memory; field stores would let it go into registers. */
static inline void VecSet(fx32 *v, fx32 x, fx32 y, fx32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VecCopy(UnkVec_01ffedd4 *d, const UnkVec_01ffedd4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Transforms a local sphere (pos, radius) to world space. */
BOOL func_01ffedd4(UnkStruct_01ffedd4 *o, UnkVec_01ffedd4 *out, fx32 *outRadius, u32 *outF44) {
    if (!o->enabled) {
        return FALSE;
    }
    *outF44 = o->f44;
    if (o->useRot) {
        if (!o->useScale) {
            func_020ccd04(&o->pos, o->rot, out);
            VecAdd(out, o->trans, out);
            *outRadius = o->radius;
            return TRUE;
        } else {
            func_020ccd04(&o->pos, o->rot, out);
            VecScale(out, *o->scale, out);
            VecAdd(out, o->trans, out);
            *outRadius = FX_Mul(o->radius, *o->scale);
            return TRUE;
        }
    } else {
        if (!o->useScale) {
            func_020cdaac(&o->pos, o->trans, out);
            *outRadius = o->radius;
            return TRUE;
        } else {
            UnkVec_01ffedd4 scaled;
            fx32 s = *o->scale;
            VecSet((fx32 *)&scaled, FX_Mul(o->pos.x, s), FX_Mul(o->pos.y, s), FX_Mul(o->pos.z, s));
            VecCopy(out, &scaled);
            VecAdd(out, o->trans, out);
            *outRadius = FX_Mul(o->radius, *o->scale);
            return TRUE;
        }
    }
}
