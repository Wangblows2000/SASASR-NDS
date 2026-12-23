// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x02103d34-0x02103d3c
#include <nitro/types.h>
#include "game/Entities/BoostPad.h"
#include "game/Entities/Entity.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Mgr_0200e43c Mgr_0200e43c;
typedef struct Mtx_0200e43c Mtx_0200e43c;
typedef struct Slot_0200e43c Slot_0200e43c;
typedef struct TriTbl_0200e43c TriTbl_0200e43c;
typedef struct Tri_0200e43c Tri_0200e43c;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;
typedef struct World_0200e43c World_0200e43c;

struct Mtx_0200e43c {
    VecFx32 r[3];
};

struct Tri_0200e43c {
    VecFx32 pos;
    s16 n[3];
    u8 pad12[0x20 - 0x12];
};

struct TriTbl_0200e43c {
    Tri_0200e43c *tris;
};

struct World_0200e43c {
    u8 pad0[0x2658];
    TriTbl_0200e43c *f2658;
};

struct Slot_0200e43c {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
};

struct Mgr_0200e43c {
    s32 cur;
    u8 pad4[8];
    Slot_0200e43c *slots;
};

static inline fx32 FxMul_0200e43c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

/* Two separate file-scope variables defined here: CodeWarrior addresses both from one
   pool word (section anchor), and schedules them differently from fields of one struct. */
extern "C" fx32 kBoostPadHeight = 0x2000;
static fx32 sProbeHeight_0200e43c = 0xa000; /* 0x02103d38 */

#pragma thumb on

static inline void Scale_0200e43c(s32 *out, const VecFx32 *v, fx32 s)
{
    fx32 z = FxMul_0200e43c(v->z, s);
    fx32 y = FxMul_0200e43c(v->y, s);
    fx32 x = FxMul_0200e43c(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0200e43c(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0200e43c(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Neg_0200e43c(s32 *out, const VecFx32 *v)
{
    fx32 z = -v->z;
    fx32 y = -v->y;
    fx32 x = -v->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void NegF_0200e43c(s32 *out, const VecFx32 *v)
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

static inline VecFx32 Norm_0200e43c(VecFx32 v)
{
    VEC_Normalize(&v, &v);
    return v;
}

void BoostPad_PlaceOnTrack(BoostPad *self)
{
    World_0200e43c **wp = (World_0200e43c **)&gTrack;
    RayHit hit;
    VecFx32 up;
    VecFx32 fwd;
    VecFx32 side;
    VecFx32 n;
    VecFx32 start;
    VecFx32 s;
    VecFx32 dir;
    VecFx32 p;
    VecFx32 s2;
    VecFx32 d;
    VecFx32 nf;
    VecFx32 t2;
    VecFx32 t1;
    VecFx32 v;
    VecFx32 u;
    s32 idx;
    s32 nxt;
    Tri_0200e43c *tri;

    idx = Track_FindNearestPathNode((Track *)*wp, (Vec_020339e8 *)&self->base.position);
    nxt = Track_GetNextPathNode((Track *)*wp, idx);
    tri = &(*wp)->f2658->tris[idx];
    {
        const s16 *q = tri->n;
        FromS16_0200e43c((s32 *)&n, q);
    }
    up = n;
    Neg_0200e43c((s32 *)&dir, &n);
    Scale_0200e43c((s32 *)&s, &up, sProbeHeight_0200e43c);
    Add_0200e43c((s32 *)&start, &self->base.position, &s);
    if (Track_Raycast((World_01ffe080_Track_Raycast *)*wp, (const Vec_01ffe080 *)&start, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0x14000)) {
        Entity_SetTrackSection((u8 *)self, hit.section);
        up = hit.normal;
        Scale_0200e43c((s32 *)&s2, &hit.normal, kBoostPadHeight);
        Add_0200e43c((s32 *)&p, &hit.pos, &s2);
        self->base.position = p;
    }
    if ((*(Mgr_0200e43c * *)&gTrackTable)->slots[(*(Mgr_0200e43c * *)&gTrackTable)->cur].f24) {
        const Mtx_0200e43c *mp = &(*(Mtx_0200e43c *)&self->base.rotation);
        const VecFx32 *row = &mp->r[2];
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
    (*(Mtx_0200e43c *)&self->base.rotation).r[0] = nf;
    (*(Mtx_0200e43c *)&self->base.rotation).r[1] = up;
    (*(Mtx_0200e43c *)&self->base.rotation).r[2] = side;
    t1 = (*(Mtx_0200e43c *)&self->base.rotation).r[1];
    VEC_Normalize(&t1, &t1);
    u = t1;
    {
        const Mtx_0200e43c *mp = &(*(Mtx_0200e43c *)&self->base.rotation);
        const VecFx32 *row = &mp->r[2];
        t2 = *row;
    }
    VEC_Normalize(&t2, &t2);
    v = t2;
    VEC_CrossProduct(&u, &v, &(*(Mtx_0200e43c *)&self->base.rotation).r[0]);
    VEC_Normalize(&(*(Mtx_0200e43c *)&self->base.rotation).r[0], &(*(Mtx_0200e43c *)&self->base.rotation).r[0]);
    {
        Mtx_0200e43c *mp = &(*(Mtx_0200e43c *)&self->base.rotation);
        VecFx32 *row = &mp->r[2];
        VEC_CrossProduct(&(*(Mtx_0200e43c *)&self->base.rotation).r[0], &u, row);
    }
    {
        Mtx_0200e43c *mp = &(*(Mtx_0200e43c *)&self->base.rotation);
        VecFx32 *row = &mp->r[2];
        VEC_Normalize(row, row);
    }
    (*(Mtx_0200e43c *)&self->base.rotation).r[1] = u;
    self->pathNode = idx;
}

#pragma thumb reset
