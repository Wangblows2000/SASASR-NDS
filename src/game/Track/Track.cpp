// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

/* v0 indexes the corner; v1 and v2 index the two edge vectors. */

#pragma always_inline on

/* The s32 * outputs keep the vectors in memory. */
static inline void Cross_01ffdae8(const VecFx32 *a, const VecFx32 *b, s32 *o)
{
    fx32 x = (fx32)(((s64)a->y * b->z - (s64)a->z * b->y) >> 12);
    fx32 y = (fx32)(((s64)a->z * b->x - (s64)a->x * b->z) >> 12);
    fx32 z = (fx32)(((s64)a->x * b->y - (s64)a->y * b->x) >> 12);
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline fx32 Dot_01ffdae8(const VecFx32 *a, const VecFx32 *b)
{
    return (fx32)(((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z) >> 12);
}

static inline s64 Dot64_01ffdae8(const VecFx32 *a, const VecFx32 *b)
{
    return ((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z) >> 12;
}

static inline void Sub_01ffdae8(s32 *o, const VecFx32 *a, const VecFx32 *b)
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
static inline BOOL RayTri_01ffdae8(const VecFx32 *pos, const VecFx32 *dir, const VecFx32 *v0,
                                   const VecFx32 *e1, const VecFx32 *e2, fx32 *out)
{
    VecFx32 t;
    VecFx32 p;
    VecFx32 q;
    VecFx32 tmp;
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

static inline void Scale_01ffdae8(s32 *o, const VecFx32 *a, fx32 s)
{
    fx32 z = FxMul_01ffdae8(a->z, s);
    fx32 y = FxMul_01ffdae8(a->y, s);
    fx32 x = FxMul_01ffdae8(a->x, s);
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void Add_01ffdae8(s32 *o, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

/* Nearest hit of a ray with the triangles listed for one grid cell. */
BOOL Track_RaycastCell(Track *o, const GridCell *cell, const VecFx32 *pos,
                   const VecFx32 *spos, const VecFx32 *dir, u32 mask, RayHit *out)
{
    fx32 best;
    const TrackTriangle *hit;
    s32 i;
    const u16 *list;
    s32 n;
    s32 j;

    if (cell->any == 0) {
        return FALSE;
    }
    best = 0x7fffffff;
    hit = (const TrackTriangle *)NULL;
    for (i = 0; i < 3; i++) {
        if (mask & (1 << i)) {
            switch (i) {
            case 0:
                list = cell->list[0];
                n = cell->count[0];
                break;
            case 1:
                list = cell->list[1];
                n = cell->count[1];
                break;
            case 2:
                n = cell->count[2];
                list = cell->list[2];
                break;
            }
            j = 0;
            if (n > 0) {
                for (; j < n; j++) {
                    const TrackTriangle *tri = &o->triangles[list[j]];
                    const VecFx32 *e2;
                    const VecFx32 *e1;
                    const VecFx32 *v0;
                    const VecFx32 *verts = gCollisionTrack->vertices;
                    fx32 t;
                    e2 = &verts[tri->e2];
                    e1 = &verts[tri->e1];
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
    o->lastHit = (TrackTriangle *)hit;
    out->dist = best << 3;
    {
        VecFx32 r;
        VecFx32 s;
        Scale_01ffdae8((s32 *)&s, dir, out->dist);
        Add_01ffdae8((s32 *)&r, pos, &s);
        Copy_01ffdae8((s32 *)&out->pos, (s32 *)&r);
    }
    out->normal.x = hit->normal[0];
    out->normal.y = hit->normal[1];
    out->normal.z = hit->normal[2];
    out->section = hit->attr & 0xff;
    out->surface = 1 << ((hit->attr & 0xff00) >> 8);
    out->colour = hit->colour;
    return TRUE;
}
#pragma always_inline reset

struct Vec_01ffe080 {
    fx32 x, y, z;
    Vec_01ffe080() {}
    Vec_01ffe080 &operator=(const Vec_01ffe080 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Hit_01ffe080_Track_Raycast {
    Vec_01ffe080 pos;
    fx32 fc;
    Vec_01ffe080 nrm;
    s32 f1c;
    s32 f20;
    u16 f24;
};

typedef struct {
    void *cell;
    u8 ok;
    Hit_01ffe080_Track_Raycast hit;
} Cand_01ffe080_Track_Raycast;

struct World_01ffe080_Track_Raycast {
    u8 pad0[0x230];
    Vec_01ffe080 *f230;
    u8 pad234[0x244 - 0x234];
    s64 f244;
    s64 f24c;
    void *f254[48][48]; /* collision grid cells */
};

static inline fx32 FxMul_01ffe080(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }
static inline s32 CellIdx_01ffe080(s32 d, s64 scale) { return (s32)((scale * d + 0x80000000LL) >> 32) >> 12; }

static inline void Set_01ffe080(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Ray cast: tests the up to four grid cells between start and start + dir * len, returns the nearest hit. */
BOOL Track_Raycast(World_01ffe080_Track_Raycast *w, const Vec_01ffe080 *start, const Vec_01ffe080 *dir, s32 a, Hit_01ffe080_Track_Raycast *hit, fx32 len)
{
    Cand_01ffe080_Track_Raycast c[4];
    s32 sh[3];
    Vec_01ffe080 end;
    Vec_01ffe080 d;
    s32 x0, z0, x1, z1;
    s32 n, best, bestDist, i;

    Set_01ffe080(sh, start->x >> 3, start->y >> 3, start->z >> 3);
    x0 = CellIdx_01ffe080(start->x - w->f230->x, w->f244);
    z0 = CellIdx_01ffe080(start->z - w->f230->z, w->f24c);
    if (x0 < 0 || z0 < 0 || x0 >= 48 || z0 >= 48) {
        return FALSE;
    }
    Set_01ffe080((s32 *)&d, FxMul_01ffe080(dir->x, len), FxMul_01ffe080(dir->y, len), FxMul_01ffe080(dir->z, len));
    Set_01ffe080((s32 *)&end, start->x + d.x, start->y + d.y, start->z + d.z);
    x1 = CellIdx_01ffe080(end.x - w->f230->x, w->f244);
    z1 = CellIdx_01ffe080(end.z - w->f230->z, w->f24c);
    if (x1 < 0) x1 = 0;
    if (z1 < 0) z1 = 0;
    if (x1 >= 48) x1 = 47;
    if (z1 >= 48) z1 = 47;
    c[0].cell = w->f254[x0][z0];
    n = 1;
    if (x0 != x1 || z0 != z1) {
        c[1].cell = w->f254[x1][z1];
        n++;
        if (x0 != x1 && z0 != z1) {
            c[2].cell = w->f254[x0][z1];
            c[3].cell = w->f254[x1][z0];
            n += 2;
        }
    }
    bestDist = 0x7fffffff;
    best = -1;
    for (i = 0; i < n; i++) {
        c[i].ok = ((u8 (*)(World_01ffe080_Track_Raycast *, void *, const Vec_01ffe080 *, s32 *, const Vec_01ffe080 *, s32, Hit_01ffe080_Track_Raycast *))Track_RaycastCell)(w, c[i].cell, start, sh, dir, a, &c[i].hit);
        if (c[i].ok && c[i].hit.fc < bestDist) {
            best = i;
            bestDist = c[i].hit.fc;
        }
    }
    if (best < 0) {
        return FALSE;
    }
    *hit = c[best].hit;
    return TRUE;
}

struct Vec_01ffe3c0 {
    fx32 x, y, z;
    Vec_01ffe3c0() {}
    /* The casts here and in operator= keep vectors in memory; plain field stores let them go into registers. */
    Vec_01ffe3c0(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_01ffe3c0 &operator=(const Vec_01ffe3c0 &o)
    {
        ((fx32 *)this)[0] = o.x;
        ((fx32 *)this)[1] = o.y;
        ((fx32 *)this)[2] = o.z;
        return *this;
    }
    Vec_01ffe3c0 &operator+=(const Vec_01ffe3c0 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Vec_01ffe3c0 &operator-=(const Vec_01ffe3c0 &o)
    {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    Vec_01ffe3c0 operator+(const Vec_01ffe3c0 &o) const
    {
        return Vec_01ffe3c0(x + o.x, y + o.y, z + o.z);
    }
    Vec_01ffe3c0 operator-(const Vec_01ffe3c0 &o) const
    {
        return Vec_01ffe3c0(x - o.x, y - o.y, z - o.z);
    }
    Vec_01ffe3c0 operator>>(int s) const
    {
        return Vec_01ffe3c0(x >> s, y >> s, z >> s);
    }
    static fx32 Mul(fx32 a, fx32 b)
    {
        return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
    }
    Vec_01ffe3c0 operator*(fx32 s) const
    {
        return Vec_01ffe3c0(Mul(x, s), Mul(y, s), Mul(z, s));
    }
};

struct Hit_01ffe3c0_Track_UpdateRay {
    Vec_01ffe3c0 pos;
    fx32 dist;
    u8 pad10[0x18];
};

struct Tri_01ffe3c0_Track_UpdateRay {
    Vec_01ffe3c0 v0;
    Vec_01ffe3c0 e1;
    Vec_01ffe3c0 e2;
};

struct Ray_01ffe3c0_Track_UpdateRay {
    Vec_01ffe3c0 pos;
    Vec_01ffe3c0 dir;
    s32 f18;
    fx32 f1c;
    s32 interval;
    u8 hit;
    u8 fresh;
    u8 pad26[2];
    Hit_01ffe3c0_Track_UpdateRay res;
    Tri_01ffe3c0_Track_UpdateRay tri;
    s32 timer;
};

struct Map_01ffe3c0_Track_UpdateRay {
    u8 pad0[0x234];
    Vec_01ffe3c0 *verts;
};

#pragma always_inline on

#define M64(a, b) ((u64)(s64)(a) * (u64)(s64)(b))

/* The pointer locals (b first) and the x, y, z locals decide the load order. */
static inline void Cross_01ffe3c0(const Vec_01ffe3c0 &a, const Vec_01ffe3c0 &b, fx32 *o)
{
    const Vec_01ffe3c0 *pb = &b;
    const Vec_01ffe3c0 *pa = &a;
    fx32 x = (fx32)((M64(pa->y, pb->z) - M64(pa->z, pb->y)) >> 12);
    fx32 y = (fx32)((M64(pa->z, pb->x) - M64(pa->x, pb->z)) >> 12);
    fx32 z = (fx32)((M64(pa->x, pb->y) - M64(pa->y, pb->x)) >> 12);
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline s64 Dot_01ffe3c0(const Vec_01ffe3c0 &a, const Vec_01ffe3c0 &b)
{
    const Vec_01ffe3c0 *pa = &a;
    const Vec_01ffe3c0 *pb = &b;
    return (s64)(M64(pa->x, pb->x) + M64(pa->y, pb->y) + M64(pa->z, pb->z)) >> 12;
}

/* v scaled to length k */
static inline Vec_01ffe3c0 SetLen_01ffe3c0(const Vec_01ffe3c0 &v, fx32 k)
{
    Vec_01ffe3c0 n;
    n = v;
    VEC_Normalize((const VecFx32 *)&n, (VecFx32 *)&n);
    return n * k;
}

/* Ray/triangle intersection (Moller-Trumbore), front faces only. */
static inline BOOL RayTri_01ffe3c0(const Vec_01ffe3c0 &p, const Vec_01ffe3c0 &d, const Vec_01ffe3c0 &v0,
                                   const Vec_01ffe3c0 &e1, const Vec_01ffe3c0 &e2, fx32 *t)
{
    Vec_01ffe3c0 s;
    Vec_01ffe3c0 h;
    Vec_01ffe3c0 q;
    fx32 det;
    fx32 u;
    fx32 v;

    Cross_01ffe3c0(d, e2, (fx32 *)&h);
    det = (fx32)Dot_01ffe3c0(e1, h);
    if (det < 4) {
        return FALSE;
    }
    FX_InvAsync(det);
    s = p - v0;
    u = (fx32)Dot_01ffe3c0(s, h);
    if (u < 0 || u > det) {
        return FALSE;
    }
    Cross_01ffe3c0(s, e1, (fx32 *)&q);
    v = (fx32)Dot_01ffe3c0(d, q);
    if (v < 0 || u + v > det) {
        return FALSE;
    }
    s64 inv = FX_GetDivResultFx64c();
    *t = (fx32)(((u64)inv * (u64)Dot_01ffe3c0(e2, q)) >> 32);
    return TRUE;
}

#pragma thumb on

/* Ground probe with a cached triangle: re-tests the last triangle hit, and only
 * runs the full world query when that misses. The new triangle is grown a little
 * so that small movements stay inside it. */
void Track_UpdateRay(World_01ffe3c0 *w, Ray_01ffe3c0_Track_UpdateRay *o, u8 force)
{
    fx32 t;

    if (!force) {
        Vec_01ffe3c0 p = o->pos >> 3;
        if (o->hit) {
            if (RayTri_01ffe3c0(p, o->dir, o->tri.v0, o->tri.e1, o->tri.e2, &t) && t > 0) {
                t <<= 3;
                o->res.dist = t;
                o->res.pos = o->pos + o->dir * t;
                o->fresh = 0;
                return;
            }
        } else {
            o->timer++;
            if (o->timer < o->interval) {
                return;
            }
            o->timer = 0;
        }
    }
    o->hit = Track_Raycast((World_01ffe080_Track_Raycast *)w, (const Vec_01ffe080 *)&o->pos, (const Vec_01ffe080 *)&o->dir, o->f18, (Hit_01ffe080_Track_Raycast *)&o->res, o->f1c);
    if (o->hit) {
        o->tri.v0 = (*(Map_01ffe3c0_Track_UpdateRay * *)&gCollisionTrack)->verts[w->tri[0]];
        o->tri.e1 = (*(Map_01ffe3c0_Track_UpdateRay * *)&gCollisionTrack)->verts[w->tri[1]];
        o->tri.e2 = (*(Map_01ffe3c0_Track_UpdateRay * *)&gCollisionTrack)->verts[w->tri[2]];
        o->tri.v0 -= SetLen_01ffe3c0((o->tri.e1 >> 1) + (o->tri.e2 >> 1), 0x1000);
        o->tri.e1 += SetLen_01ffe3c0(o->tri.e1, 0x2000);
        o->tri.e2 += SetLen_01ffe3c0(o->tri.e2, 0x2000);
        o->fresh = 1;
    }
}

#pragma thumb reset
#pragma always_inline reset

