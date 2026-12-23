// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x02103d34-0x02103d3c
#include <nitro/types.h>

static inline fx32 FxMul_0200e43c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0200e43c {
    fx32 x, y, z;
};

typedef struct {
    Vec_0200e43c r[3];
} Mtx_0200e43c;

typedef struct {
    Vec_0200e43c pos;
    s16 n[3];
    u8 pad12[0x20 - 0x12];
} Tri_0200e43c;

typedef struct {
    Tri_0200e43c *tris;
} TriTbl_0200e43c;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_0200e43c *f2658;
} World_0200e43c;

typedef struct {
    Vec_0200e43c pos;
    s32 fc;
    Vec_0200e43c nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_0200e43c;

typedef struct {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
} Slot_0200e43c;

typedef struct {
    s32 cur;
    u8 pad4[8];
    Slot_0200e43c *slots;
} Mgr_0200e43c;

struct UnkStruct_0200e43c {
    void *vtbl;
    Vec_0200e43c pos;
    Mtx_0200e43c m;
    u8 pad34[0x54 - 0x34];
    s32 f54;
};

extern "C" {
extern World_0200e43c *gTrack;
extern Mgr_0200e43c *gTrackTable;
s32 Track_FindNearestPathNode(World_0200e43c *w, Vec_0200e43c *pos);
s32 Track_GetNextPathNode(World_0200e43c *w, s32 i);
BOOL Track_Raycast(World_0200e43c *w, Vec_0200e43c *start, Vec_0200e43c *dir, s32 a, Hit_0200e43c *hit, fx32 len);
void Entity_SetTrackSection(UnkStruct_0200e43c *self, s32 a);
void VEC_Normalize(const Vec_0200e43c *src, Vec_0200e43c *dst);
void VEC_CrossProduct(const Vec_0200e43c *a, const Vec_0200e43c *b, Vec_0200e43c *out);
void BoostPad_PlaceOnTrack(UnkStruct_0200e43c *self);
}

/* Two separate file-scope variables defined here: CodeWarrior addresses both from one
   pool word (section anchor), and schedules them differently from fields of one struct. */
extern "C" fx32 kBoostPadHeight = 0x2000;
static fx32 sProbeHeight_0200e43c = 0xa000; /* 0x02103d38 */

#pragma thumb on

static inline void Scale_0200e43c(s32 *out, const Vec_0200e43c *v, fx32 s)
{
    fx32 z = FxMul_0200e43c(v->z, s);
    fx32 y = FxMul_0200e43c(v->y, s);
    fx32 x = FxMul_0200e43c(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0200e43c(s32 *out, const Vec_0200e43c *a, const Vec_0200e43c *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0200e43c(s32 *out, const Vec_0200e43c *a, const Vec_0200e43c *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Neg_0200e43c(s32 *out, const Vec_0200e43c *v)
{
    fx32 z = -v->z;
    fx32 y = -v->y;
    fx32 x = -v->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void NegF_0200e43c(s32 *out, const Vec_0200e43c *v)
{
    out[0] = -v->x;
    out[1] = -v->y;
    out[2] = -v->z;
}

static inline void FromS16_0200e43c(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline Vec_0200e43c Norm_0200e43c(Vec_0200e43c v)
{
    VEC_Normalize(&v, &v);
    return v;
}

void BoostPad_PlaceOnTrack(UnkStruct_0200e43c *self)
{
    World_0200e43c **wp = &gTrack;
    Hit_0200e43c hit;
    Vec_0200e43c up;
    Vec_0200e43c fwd;
    Vec_0200e43c side;
    Vec_0200e43c n;
    Vec_0200e43c start;
    Vec_0200e43c s;
    Vec_0200e43c dir;
    Vec_0200e43c p;
    Vec_0200e43c s2;
    Vec_0200e43c d;
    Vec_0200e43c nf;
    Vec_0200e43c t2;
    Vec_0200e43c t1;
    Vec_0200e43c v;
    Vec_0200e43c u;
    s32 idx;
    s32 nxt;
    Tri_0200e43c *tri;

    idx = Track_FindNearestPathNode(*wp, &self->pos);
    nxt = Track_GetNextPathNode(*wp, idx);
    tri = &(*wp)->f2658->tris[idx];
    {
        const s16 *q = tri->n;
        FromS16_0200e43c((s32 *)&n, q);
    }
    up = n;
    Neg_0200e43c((s32 *)&dir, &n);
    Scale_0200e43c((s32 *)&s, &up, sProbeHeight_0200e43c);
    Add_0200e43c((s32 *)&start, &self->pos, &s);
    if (Track_Raycast(*wp, &start, &dir, 1, &hit, 0x14000)) {
        Entity_SetTrackSection(self, hit.f20);
        up = hit.nrm;
        Scale_0200e43c((s32 *)&s2, &hit.nrm, kBoostPadHeight);
        Add_0200e43c((s32 *)&p, &hit.pos, &s2);
        self->pos = p;
    }
    if (gTrackTable->slots[gTrackTable->cur].f24) {
        const Mtx_0200e43c *mp = &self->m;
        const Vec_0200e43c *row = &mp->r[2];
        fwd = *row;
    } else {
        Tri_0200e43c *tris = (*wp)->f2658->tris;
        Sub_0200e43c((s32 *)&d, &tris[nxt].pos, &tris[idx].pos);
        fwd = d;
    }
    VEC_Normalize(&fwd, &fwd);
    VEC_CrossProduct(&fwd, &up, &side);
    VEC_CrossProduct(&side, &up, &fwd);
    Neg_0200e43c((s32 *)&nf, &fwd);
    self->m.r[0] = nf;
    self->m.r[1] = up;
    self->m.r[2] = side;
    t1 = self->m.r[1];
    VEC_Normalize(&t1, &t1);
    u = t1;
    {
        const Mtx_0200e43c *mp = &self->m;
        const Vec_0200e43c *row = &mp->r[2];
        t2 = *row;
    }
    VEC_Normalize(&t2, &t2);
    v = t2;
    VEC_CrossProduct(&u, &v, &self->m.r[0]);
    VEC_Normalize(&self->m.r[0], &self->m.r[0]);
    {
        Mtx_0200e43c *mp = &self->m;
        Vec_0200e43c *row = &mp->r[2];
        VEC_CrossProduct(&self->m.r[0], &u, row);
    }
    {
        Mtx_0200e43c *mp = &self->m;
        Vec_0200e43c *row = &mp->r[2];
        VEC_Normalize(row, row);
    }
    self->m.r[1] = u;
    self->f54 = idx;
}

#pragma thumb reset
