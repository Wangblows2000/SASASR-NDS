// data: 0x021041d0-0x021041d8
#include <nitro/types.h>
#include "game/Entities/Gate.h"
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Mtx_020174a8 Mtx_020174a8;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

struct Mtx_020174a8 {
    VecFx32 r[3];
};

/* Two separate variables defined here: both are addressed from one pool word, and
   the second is scheduled differently from an element of one array. */
fx32 sGateTuning = 0x2000;
static fx32 sProbe_020174a8 = 0xa000; /* 0x021041d4 */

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

static inline void Neg2_020174a8(s32 *out, const VecFx32 *v)
{
    out[0] = -v->x;
    out[1] = -v->y;
    out[2] = -v->z;
}

static inline void Scale_020174a8(VecFx32 *out, VecFx32 *a, fx32 k)
{
    SetV_020174a8((s32 *)out, FxMul_020174a8(a->x, k), FxMul_020174a8(a->y, k), FxMul_020174a8(a->z, k));
}

static inline void SubV_020174a8(VecFx32 *out, VecFx32 *a, VecFx32 *b)
{
    SetV_020174a8((s32 *)out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void Ortho_020174a8(Mtx_020174a8 *m, VecFx32 *a, VecFx32 *b, VecFx32 *t1, VecFx32 *t2)
{
    FromS32_020174a8((s32 *)t1, (s32 *)(VecFx32 *)((u32)&m->r[1]));
    VEC_Normalize(t1, t1);
    FromS32_020174a8((s32 *)a, (s32 *)t1);
    FromS32_020174a8((s32 *)t2, (s32 *)(VecFx32 *)((u32)&m->r[2]));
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
void Gate_PlaceOnTrack(Gate *o)
{
    VecFx32 neg;
    VecFx32 start;
    RayHit out;
    VecFx32 dir;
    VecFx32 side;
    Mtx_020174a8 m;
    VecFx32 n;
    VecFx32 t;
    VecFx32 sc;
    VecFx32 sc2;
    VecFx32 t2;
    VecFx32 t1;
    VecFx32 b;
    VecFx32 a;
    PathNode *tri;
    s32 idx;

    idx = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)&o->base.position);
    FromS16_020174a8((s32 *)&n, gTrack->path->nodes[idx].up);
    Neg2_020174a8((s32 *)&neg, &n);
    Scale_020174a8(&sc, &neg, sProbe_020174a8);
    SubV_020174a8(&t, &o->base.position, &sc);
    start.x = t.x;
    start.y = t.y;
    start.z = t.z;
    if (Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&start, (const Vec_01ffe080 *)&neg, 1, (Hit_01ffe080_Track_Raycast *)&out, 0x1e000)) {
        Entity_SetTrackSection((u8 *)o, out.section);
        if (o->clampToGround != 0) {
            tri = &gTrack->path->nodes[idx];
            SubV_020174a8(&dir, &gTrack->path->nodes[Track_GetNextPathNode(gTrack, idx)].pos, &tri->pos);
            VEC_Normalize(&dir, &dir);
            VEC_CrossProduct(&dir, &out.normal, &side);
            VEC_Normalize(&side, &side);
            VEC_CrossProduct(&side, &out.normal, &dir);
            VEC_Normalize(&dir, &dir);
            FromS32_020174a8((s32 *)&m.r[0], (s32 *)&side);
            FromS32_020174a8((s32 *)&m.r[1], (s32 *)&out.normal);
            FromS32_020174a8((s32 *)&m.r[2], (s32 *)&dir);
            FromS32_020174a8((s32 *)&start, (s32 *)&out.pos);
            Scale_020174a8(&sc2, &out.normal, sGateTuning);
            start.x += sc2.x;
            start.y += sc2.y;
            start.z += sc2.z;
            o->base.position.x = start.x;
            o->base.position.y = start.y;
            o->base.position.z = start.z;
            (*(Mtx_020174a8 *)&o->base.rotation) = m;
        }
    }
    Ortho_020174a8(&(*(Mtx_020174a8 *)&o->base.rotation), &a, &b, &t1, &t2);
    o->pathNode = idx;
}
#pragma thumb reset
