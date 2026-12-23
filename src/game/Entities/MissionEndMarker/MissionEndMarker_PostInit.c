// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

static inline fx32 FxMul_0201837c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct SVec_0201837c {
    s16 x, y, z;
};

struct Vec_0201837c {
    fx32 x, y, z;
    Vec_0201837c() {}
    Vec_0201837c(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201837c(const Vec_0201837c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_0201837c &operator=(const Vec_0201837c &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_0201837c &operator+=(const Vec_0201837c &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Vec_0201837c operator*(fx32 s) const
    {
        return Vec_0201837c(FxMul_0201837c(x, s), FxMul_0201837c(y, s), FxMul_0201837c(z, s));
    }
};

struct Tri_0201837c {
    Vec_0201837c pos;
    SVec_0201837c up;      /* 0x0c */
    SVec_0201837c fwd;     /* 0x12 */
    u8 pad18[0x20 - 0x18];
};

struct TriTbl_0201837c {
    Tri_0201837c *tris;
};

struct World_0201837c {
    u8 pad0[0x2658];
    TriTbl_0201837c *f2658;
};

struct UnkCfg_0201837c {
    fx32 f0;
    fx32 f4;
};

struct Mtx_0201837c {
    Vec_0201837c r[3];
};

struct Obj_0201837c {
    u8 pad0[4];
    Vec_0201837c pos;     /* 0x04 */
    Mtx_0201837c mtx;     /* 0x10 */
    u8 pad34[0x50 - 0x34];
    u8 f50[0x68 - 0x50];  /* 0x50 */
    s32 f68;
    Vec_0201837c vel;     /* 0x6c */
    Vec_0201837c prev;    /* 0x78 */
};

extern "C" {
extern World_0201837c *gTrack;
extern UnkCfg_0201837c kMissionEndMarkerTuning;
extern void *gMinimap;

s32 Track_FindNearestPathNode(World_0201837c *g, Vec_0201837c *pos);
void VEC_CrossProduct(const Vec_0201837c *a, const Vec_0201837c *b, Vec_0201837c *out);
void VEC_Normalize(const Vec_0201837c *a, Vec_0201837c *b);
void Minimap_AddItem(void *a, void *b);
BOOL MissionEndMarker_PostInit(Obj_0201837c *o);
}

static inline void S2V_0201837c(s32 *v, const s16 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void SetV_0201837c(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_0201837c(Vec_0201837c *out, Vec_0201837c *a, fx32 k)
{
    SetV_0201837c((s32 *)out, FxMul_0201837c(a->x, k), FxMul_0201837c(a->y, k), FxMul_0201837c(a->z, k));
}

static inline void Cpy_0201837c(Vec_0201837c *d, const Vec_0201837c *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Ortho_0201837c(Mtx_0201837c *m, Vec_0201837c *a, Vec_0201837c *b, Vec_0201837c *t1, Vec_0201837c *t2)
{
    Cpy_0201837c(t1, (Vec_0201837c *)((u32)&m->r[1]));
    VEC_Normalize(t1, t1);
    *a = *t1;
    Cpy_0201837c(t2, (Vec_0201837c *)((u32)&m->r[2]));
    VEC_Normalize(t2, t2);
    *b = *t2;
    VEC_CrossProduct(a, b, &m->r[0]);
    VEC_Normalize(&m->r[0], &m->r[0]);
    VEC_CrossProduct(&m->r[0], a, &m->r[2]);
    VEC_Normalize(&m->r[2], &m->r[2]);
    m->r[1].x = a->x;
    m->r[1].y = a->y;
    m->r[1].z = a->z;
}


#pragma thumb on
BOOL MissionEndMarker_PostInit(Obj_0201837c *o)
{
    Vec_0201837c c;
    Vec_0201837c v1;
    Vec_0201837c v2;
    Vec_0201837c v3;
    Vec_0201837c d;
    Vec_0201837c n2;
    Vec_0201837c n1;
    Vec_0201837c b;
    Vec_0201837c a;

    o->f68 = Track_FindNearestPathNode(gTrack, &o->pos);
    o->pos = gTrack->f2658->tris[o->f68].pos;
    S2V_0201837c((s32 *)&v1, (s16 *)&gTrack->f2658->tris[o->f68].fwd);
    o->mtx.r[0] = v1;
    S2V_0201837c((s32 *)&v2, (s16 *)&gTrack->f2658->tris[o->f68].up);
    o->mtx.r[1] = v2;
    S2V_0201837c((s32 *)&v3, (s16 *)&gTrack->f2658->tris[o->f68].up);
    o->vel = v3;
    Scale_0201837c(&d, &o->vel, kMissionEndMarkerTuning.f4);
    o->pos += d;
    o->vel.x = FxMul_0201837c(o->vel.x, kMissionEndMarkerTuning.f0);
    o->vel.y = FxMul_0201837c(o->vel.y, kMissionEndMarkerTuning.f0);
    o->vel.z = FxMul_0201837c(o->vel.z, kMissionEndMarkerTuning.f0);
    { Mtx_0201837c *m = &o->mtx; VEC_CrossProduct(&m->r[0], (Vec_0201837c *)((u32)&m->r[1]), &c); }
    o->mtx.r[2] = c;
    Ortho_0201837c(&o->mtx, &a, &b, &n1, &n2);
    o->prev = o->pos;
    Minimap_AddItem(gMinimap, o->f50);
    return TRUE;
}
#pragma thumb reset
