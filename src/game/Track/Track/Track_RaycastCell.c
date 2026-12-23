#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_01ffdae8;

/* v0 indexes the corner; v1 and v2 index the two edge vectors. */
typedef struct {
    u16 v0, v1, v2;
    s16 nx, ny, nz;
    u16 attr;
    u16 fe;
} Tri_01ffdae8;

typedef struct {
    u16 any;
    u16 n[3];
    const u16 *list[3];
} Cell_01ffdae8;

typedef struct {
    Vec_01ffdae8 pos;
    fx32 t;
    s32 nx, ny, nz;
    u32 mask;
    s32 kind;
    u16 fe;
} Hit_01ffdae8;

typedef struct {
    u8 pad0[0x234];
    const Vec_01ffdae8 *verts;
    const Tri_01ffdae8 *tris;
    u8 pad23c[0x2654 - 0x23c];
    const Tri_01ffdae8 *hit;
} Obj_01ffdae8;

#pragma always_inline on

extern Obj_01ffdae8 *gCollisionTrack;
extern void FX_InvAsync(fx32 x);
extern s64 FX_GetDivResultFx64c(void);

/* The s32 * outputs keep the vectors in memory. */
static inline void Cross_01ffdae8(const Vec_01ffdae8 *a, const Vec_01ffdae8 *b, s32 *o)
{
    fx32 x = (fx32)(((s64)a->y * b->z - (s64)a->z * b->y) >> 12);
    fx32 y = (fx32)(((s64)a->z * b->x - (s64)a->x * b->z) >> 12);
    fx32 z = (fx32)(((s64)a->x * b->y - (s64)a->y * b->x) >> 12);
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline fx32 Dot_01ffdae8(const Vec_01ffdae8 *a, const Vec_01ffdae8 *b)
{
    return (fx32)(((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z) >> 12);
}

static inline s64 Dot64_01ffdae8(const Vec_01ffdae8 *a, const Vec_01ffdae8 *b)
{
    return ((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z) >> 12;
}

static inline void Sub_01ffdae8(s32 *o, const Vec_01ffdae8 *a, const Vec_01ffdae8 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void Copy_01ffdae8(s32 *o, const s32 *v)
{
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
}

static inline fx32 FxMul_01ffdae8(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

/* Ray against triangle: *out is the hit distance along dir. */
static inline BOOL RayTri_01ffdae8(const Vec_01ffdae8 *pos, const Vec_01ffdae8 *dir, const Vec_01ffdae8 *v0,
                                   const Vec_01ffdae8 *e1, const Vec_01ffdae8 *e2, fx32 *out)
{
    Vec_01ffdae8 t;
    Vec_01ffdae8 p;
    Vec_01ffdae8 q;
    Vec_01ffdae8 tmp;
    fx32 det;
    fx32 u;
    fx32 v;
    s64 inv;

    Cross_01ffdae8(dir, e2, (s32 *)&p);
    det = Dot_01ffdae8(e1, &p);
    if (det < 4) {
        return FALSE;
    }
    FX_InvAsync(det);
    Sub_01ffdae8((s32 *)&tmp, pos, v0);
    Copy_01ffdae8((s32 *)&t, (s32 *)&tmp);
    u = Dot_01ffdae8(&t, &p);
    if (u < 0 || u > det) {
        return FALSE;
    }
    Cross_01ffdae8(&t, e1, (s32 *)&q);
    v = Dot_01ffdae8(dir, &q);
    if (v < 0 || u + v > det) {
        return FALSE;
    }
    inv = FX_GetDivResultFx64c();
    *out = (fx32)((inv * Dot64_01ffdae8(e2, &q)) >> 32);
    return TRUE;
}

static inline void Scale_01ffdae8(s32 *o, const Vec_01ffdae8 *a, fx32 s)
{
    fx32 z = FxMul_01ffdae8(a->z, s);
    fx32 y = FxMul_01ffdae8(a->y, s);
    fx32 x = FxMul_01ffdae8(a->x, s);
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void Add_01ffdae8(s32 *o, const Vec_01ffdae8 *a, const Vec_01ffdae8 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

/* Nearest hit of a ray with the triangles listed for one grid cell. */
BOOL Track_RaycastCell(Obj_01ffdae8 *o, const Cell_01ffdae8 *cell, const Vec_01ffdae8 *pos,
                   const Vec_01ffdae8 *spos, const Vec_01ffdae8 *dir, u32 mask, Hit_01ffdae8 *out)
{
    fx32 best;
    const Tri_01ffdae8 *hit;
    s32 i;
    const u16 *list;
    s32 n;
    s32 j;

    if (cell->any == 0) {
        return FALSE;
    }
    best = 0x7fffffff;
    hit = NULL;
    for (i = 0; i < 3; i++) {
        if (mask & (1 << i)) {
            switch (i) {
            case 0:
                list = cell->list[0];
                n = cell->n[0];
                break;
            case 1:
                list = cell->list[1];
                n = cell->n[1];
                break;
            case 2:
                n = cell->n[2];
                list = cell->list[2];
                break;
            }
            j = 0;
            if (n > 0) {
                for (; j < n; j++) {
                    const Tri_01ffdae8 *tri = &o->tris[list[j]];
                    const Vec_01ffdae8 *e2;
                    const Vec_01ffdae8 *e1;
                    const Vec_01ffdae8 *v0;
                    const Vec_01ffdae8 *verts = gCollisionTrack->verts;
                    fx32 t;
                    e2 = &verts[tri->v2];
                    e1 = &verts[tri->v1];
                    v0 = &verts[tri->v0];
                    if (RayTri_01ffdae8(spos, dir, v0, e1, e2, &t) && t > 0) {
                        if (t < best) {
                            best = t;
                            hit = tri;
                        }
                    }
                }
            }
        }
    }
    if (best == 0x7fffffff) {
        return FALSE;
    }
    o->hit = hit;
    out->t = best << 3;
    {
        Vec_01ffdae8 r;
        Vec_01ffdae8 s;
        Scale_01ffdae8((s32 *)&s, dir, out->t);
        Add_01ffdae8((s32 *)&r, pos, &s);
        Copy_01ffdae8((s32 *)&out->pos, (s32 *)&r);
    }
    out->nx = hit->nx;
    out->ny = hit->ny;
    out->nz = hit->nz;
    out->kind = hit->attr & 0xff;
    out->mask = 1 << ((hit->attr & 0xff00) >> 8);
    out->fe = hit->fe;
    return TRUE;
}
