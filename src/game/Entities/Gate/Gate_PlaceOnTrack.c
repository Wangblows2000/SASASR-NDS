// data: 0x021041d0-0x021041d8
#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} Vec_020174a8;

typedef struct {
    Vec_020174a8 r[3];
} Mtx_020174a8;

typedef struct {
    Vec_020174a8 pos;
    s16 n[3];
    s16 u[3];
    u8 pad18[8];
} Tri_020174a8;

typedef struct {
    Tri_020174a8 *tris;
} TriTbl_020174a8;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_020174a8 *f2658;
} World_020174a8;

typedef struct {
    Vec_020174a8 pos;
    fx32 fc;
    Vec_020174a8 nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_020174a8;

typedef struct {
    u8 pad0[4];
    Vec_020174a8 pos;   /* 0x04 */
    Mtx_020174a8 m;     /* 0x10 */
    u8 pad34[0x50 - 0x34];
    s32 f50;
    u8 pad54[4];
    u8 f58;
} Obj_020174a8;

extern World_020174a8 *gTrack;
/* Two separate variables defined here: both are addressed from one pool word, and
   the second is scheduled differently from an element of one array. */
fx32 sGateTuning = 0x2000;
static fx32 sProbe_020174a8 = 0xa000; /* 0x021041d4 */

BOOL Track_Raycast(World_020174a8 *w, Vec_020174a8 *a, Vec_020174a8 *d, s32 n, Hit_020174a8 *out, fx32 len);
s32 Track_FindNearestPathNode(World_020174a8 *w, Vec_020174a8 *p);
s32 Track_GetNextPathNode(World_020174a8 *w, s32 i);
void Entity_SetTrackSection(Obj_020174a8 *o, s32 a);
void VEC_Normalize(Vec_020174a8 *in, Vec_020174a8 *out);
void VEC_CrossProduct(Vec_020174a8 *a, Vec_020174a8 *b, Vec_020174a8 *out);

static inline fx32 FxMul_020174a8(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetV_020174a8(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void FromS16_020174a8(s32 *v, s16 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void FromS32_020174a8(s32 *v, s32 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void Neg2_020174a8(s32 *out, const Vec_020174a8 *v)
{
    out[0] = -v->x;
    out[1] = -v->y;
    out[2] = -v->z;
}

static inline void Scale_020174a8(Vec_020174a8 *out, Vec_020174a8 *a, fx32 k)
{
    SetV_020174a8((s32 *)out, FxMul_020174a8(a->x, k), FxMul_020174a8(a->y, k), FxMul_020174a8(a->z, k));
}

static inline void SubV_020174a8(Vec_020174a8 *out, Vec_020174a8 *a, Vec_020174a8 *b)
{
    SetV_020174a8((s32 *)out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void Ortho_020174a8(Mtx_020174a8 *m, Vec_020174a8 *a, Vec_020174a8 *b, Vec_020174a8 *t1, Vec_020174a8 *t2)
{
    FromS32_020174a8((s32 *)t1, (s32 *)(Vec_020174a8 *)((u32)&m->r[1]));
    VEC_Normalize(t1, t1);
    FromS32_020174a8((s32 *)a, (s32 *)t1);
    FromS32_020174a8((s32 *)t2, (s32 *)(Vec_020174a8 *)((u32)&m->r[2]));
    VEC_Normalize(t2, t2);
    FromS32_020174a8((s32 *)b, (s32 *)t2);
    VEC_CrossProduct(a, b, &m->r[0]);
    VEC_Normalize(&m->r[0], &m->r[0]);
    VEC_CrossProduct(&m->r[0], a, &m->r[2]);
    VEC_Normalize(&m->r[2], &m->r[2]);
    m->r[1].x = a->x;
    m->r[1].y = a->y;
    m->r[1].z = a->z;
}

#pragma thumb on
void Gate_PlaceOnTrack(Obj_020174a8 *o)
{
    Vec_020174a8 neg;
    Vec_020174a8 start;
    Hit_020174a8 out;
    Vec_020174a8 dir;
    Vec_020174a8 side;
    Mtx_020174a8 m;
    Vec_020174a8 n;
    Vec_020174a8 t;
    Vec_020174a8 sc;
    Vec_020174a8 sc2;
    Vec_020174a8 t2;
    Vec_020174a8 t1;
    Vec_020174a8 b;
    Vec_020174a8 a;
    Tri_020174a8 *tri;
    s32 idx;

    idx = Track_FindNearestPathNode(gTrack, &o->pos);
    FromS16_020174a8((s32 *)&n, gTrack->f2658->tris[idx].n);
    Neg2_020174a8((s32 *)&neg, &n);
    Scale_020174a8(&sc, &neg, sProbe_020174a8);
    SubV_020174a8(&t, &o->pos, &sc);
    start.x = t.x;
    start.y = t.y;
    start.z = t.z;
    if (Track_Raycast(gTrack, &start, &neg, 1, &out, 0x1e000)) {
        Entity_SetTrackSection(o, out.f20);
        if (o->f58 != 0) {
            tri = &gTrack->f2658->tris[idx];
            SubV_020174a8(&dir, &gTrack->f2658->tris[Track_GetNextPathNode(gTrack, idx)].pos, &tri->pos);
            VEC_Normalize(&dir, &dir);
            VEC_CrossProduct(&dir, &out.nrm, &side);
            VEC_Normalize(&side, &side);
            VEC_CrossProduct(&side, &out.nrm, &dir);
            VEC_Normalize(&dir, &dir);
            FromS32_020174a8((s32 *)&m.r[0], (s32 *)&side);
            FromS32_020174a8((s32 *)&m.r[1], (s32 *)&out.nrm);
            FromS32_020174a8((s32 *)&m.r[2], (s32 *)&dir);
            FromS32_020174a8((s32 *)&start, (s32 *)&out.pos);
            Scale_020174a8(&sc2, &out.nrm, sGateTuning);
            start.x += sc2.x;
            start.y += sc2.y;
            start.z += sc2.z;
            o->pos.x = start.x;
            o->pos.y = start.y;
            o->pos.z = start.z;
            o->m = m;
        }
    }
    Ortho_020174a8(&o->m, &a, &b, &t1, &t2);
    o->f50 = idx;
}
#pragma thumb reset
