// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

static inline fx32 FxMul_02011a5c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

typedef struct { s16 v[3]; } SVec_02011a5c;

struct Vec_02011a5c {
    fx32 x, y, z;
    Vec_02011a5c() {}
    Vec_02011a5c(const Vec_02011a5c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02011a5c &operator=(const Vec_02011a5c &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

static inline void Set_02011a5c(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void SetS_02011a5c(s32 *o, const SVec_02011a5c *v)
{
    o[0] = v->v[0];
    o[1] = v->v[1];
    o[2] = v->v[2];
}

static inline void Copy_02011a5c(s32 *o, const Vec_02011a5c *v)
{
    o[0] = v->x;
    o[1] = v->y;
    o[2] = v->z;
}

static inline void CopyC_02011a5c(s32 *o, const s32 *v)
{
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
}

static inline void Scale_02011a5c(s32 *o, const Vec_02011a5c *v, fx32 s)
{
    fx32 rz = FxMul_02011a5c(v->z, s);
    fx32 ry = FxMul_02011a5c(v->y, s);
    fx32 rx = FxMul_02011a5c(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Add_02011a5c(s32 *o, const Vec_02011a5c *a, const Vec_02011a5c *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Sub_02011a5c(s32 *o, const Vec_02011a5c *a, const Vec_02011a5c *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

struct Spring_02011a5c {
    Vec_02011a5c pos;
    Vec_02011a5c vel;
};

static inline void Update_02011a5c(Spring_02011a5c *s, const Vec_02011a5c *t, fx32 a)
{
    Vec_02011a5c d;
    Vec_02011a5c C;
    Vec_02011a5c B;
    Vec_02011a5c A;
    Sub_02011a5c((s32 *)&d, t, &s->pos);
    Scale_02011a5c((s32 *)&A, &d, a);
    Scale_02011a5c((s32 *)&B, &s->vel, 0x1000 - a);
    Add_02011a5c((s32 *)&C, &B, &A);
    s->vel = C;
    s->vel.x = FxMul_02011a5c(s->vel.x, 0x59a);
    s->vel.y = FxMul_02011a5c(s->vel.y, 0x59a);
    s->vel.z = FxMul_02011a5c(s->vel.z, 0x59a);
    s->pos.x += s->vel.x;
    s->pos.y += s->vel.y;
    s->pos.z += s->vel.z;
}

typedef struct {
    u8 pad0[0xc];
    SVec_02011a5c v;
    u8 pad12[0x20 - 0x12];
} Ent_02011a5c;

typedef struct {
    Ent_02011a5c *e;
} Tab_02011a5c;

typedef struct {
    u8 pad0[0x2658];
    Tab_02011a5c *f2658;
} G_02011a5c;

typedef struct {
    u8 pad0[0x3c];
    s32 f3c;
} Prm_02011a5c;

typedef struct {
    u8 pad0[8];
    Spring_02011a5c s2;
    Spring_02011a5c s1;
    Spring_02011a5c s0;
    s32 f50;
    s32 f54;
    u8 pad58[0x5c - 0x58];
    u8 f5c;
} Cam_02011a5c;

extern "C" {
extern G_02011a5c *gTrack;
extern Prm_02011a5c data_02103ff4;
s32 Track_GetNextPathNode(G_02011a5c *g, s32 idx);
BOOL PathCamera_GetSplinePoint(Cam_02011a5c *c, s32 idx, s32 flag, Vec_02011a5c *out);
void PathCamera_Update(Cam_02011a5c *c, Vec_02011a5c *o0, Vec_02011a5c *o1, Vec_02011a5c *o2, fx32 *o3);
}

#pragma thumb on

void PathCamera_Update(Cam_02011a5c *c, Vec_02011a5c *o0, Vec_02011a5c *o1, Vec_02011a5c *o2, fx32 *o3)
{
    Vec_02011a5c target;
    Vec_02011a5c up;
    Vec_02011a5c pos2;
    s32 idx;
    s32 i;

    c->f50 += 0x19a;
    if (c->f50 > data_02103ff4.f3c) {
        c->f50 -= 0x1000;
        c->f54 = Track_GetNextPathNode(gTrack, c->f54);
    }
    if (PathCamera_GetSplinePoint(c, c->f54, 1, &target)) {
        Vec_02011a5c t;
        SetS_02011a5c((s32 *)&t, &gTrack->f2658->e[c->f54].v);
        up = t;
    } else {
        Vec_02011a5c t;
        Set_02011a5c((s32 *)&t, 0, 0x1000, 0);
        up = t;
    }
    idx = c->f54;
    for (i = 0; i < 3; i++) {
        idx = Track_GetNextPathNode(gTrack, idx);
    }
    PathCamera_GetSplinePoint(c, idx, 0, &pos2);
    if (c->f5c) {
        Vec_02011a5c p0, z0, p1, z1, p2, z2;
        CopyC_02011a5c((s32 *)&p0, (const s32 *)&target);
        c->s0.pos = p0;
        Set_02011a5c((s32 *)&z0, 0, 0, 0);
        c->s0.vel = z0;
        CopyC_02011a5c((s32 *)&p1, (const s32 *)&pos2);
        c->s1.pos = p1;
        Set_02011a5c((s32 *)&z1, 0, 0, 0);
        c->s1.vel = z1;
        Set_02011a5c((s32 *)&z2, 0, 0, 0);
        CopyC_02011a5c((s32 *)&p2, (const s32 *)&up);
        c->s2.pos = p2;
        c->s2.vel = z2;
    } else {
        Update_02011a5c(&c->s0, &target, 0x200);
        Update_02011a5c(&c->s1, &pos2, 0x200);
        Update_02011a5c(&c->s2, &up, 0x133);
    }
    {
        Vec_02011a5c t0, t1, t2;
        Copy_02011a5c((s32 *)&t0, &c->s0.pos);
        *o0 = t0;
        Copy_02011a5c((s32 *)&t1, &c->s1.pos);
        *o1 = t1;
        Copy_02011a5c((s32 *)&t2, &c->s2.pos);
        *o2 = t2;
    }
    c->f5c = 0;
    *o3 = 0x14000;
}

#pragma thumb reset
