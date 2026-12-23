// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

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

struct Hit_01ffe3c0 {
    Vec_01ffe3c0 pos;
    fx32 dist;
    u8 pad10[0x18];
};

struct Tri_01ffe3c0 {
    Vec_01ffe3c0 v0;
    Vec_01ffe3c0 e1;
    Vec_01ffe3c0 e2;
};

struct Ray_01ffe3c0 {
    Vec_01ffe3c0 pos;
    Vec_01ffe3c0 dir;
    s32 f18;
    fx32 f1c;
    s32 interval;
    u8 hit;
    u8 fresh;
    u8 pad26[2];
    Hit_01ffe3c0 res;
    Tri_01ffe3c0 tri;
    s32 timer;
};

struct World_01ffe3c0 {
    u8 pad0[0x2654];
    u16 *tri;
};

struct Map_01ffe3c0 {
    u8 pad0[0x234];
    Vec_01ffe3c0 *verts;
};

extern "C" {
extern Map_01ffe3c0 *gCollisionTrack;
void FX_InvAsync(fx32 x);
s64 FX_GetDivResultFx64c(void);
void VEC_Normalize(const Vec_01ffe3c0 *a, Vec_01ffe3c0 *b);
u8 Track_Raycast(World_01ffe3c0 *w, const Vec_01ffe3c0 *pos, const Vec_01ffe3c0 *dir, s32 a, Hit_01ffe3c0 *hit, fx32 len);
void Track_UpdateRay(World_01ffe3c0 *w, Ray_01ffe3c0 *o, u8 force);
}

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
    VEC_Normalize(&n, &n);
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
void Track_UpdateRay(World_01ffe3c0 *w, Ray_01ffe3c0 *o, u8 force)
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
    o->hit = Track_Raycast(w, &o->pos, &o->dir, o->f18, &o->res, o->f1c);
    if (o->hit) {
        o->tri.v0 = gCollisionTrack->verts[w->tri[0]];
        o->tri.e1 = gCollisionTrack->verts[w->tri[1]];
        o->tri.e2 = gCollisionTrack->verts[w->tri[2]];
        o->tri.v0 -= SetLen_01ffe3c0((o->tri.e1 >> 1) + (o->tri.e2 >> 1), 0x1000);
        o->tri.e1 += SetLen_01ffe3c0(o->tri.e1, 0x2000);
        o->tri.e2 += SetLen_01ffe3c0(o->tri.e2, 0x2000);
        o->fresh = 1;
    }
}

#pragma thumb reset
