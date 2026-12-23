// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#include "w13/rand.h"

static inline fx32 FxMul_02018e30(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_02018e30 {
    fx32 x, y, z;
};

struct Mtx_02018e30 {
    Vec_02018e30 r[3];
};

typedef struct {
    Vec_02018e30 pos;
    s16 n[3];
    s16 u[3];
    u8 pad18[0x20 - 0x18];
} Tri_02018e30;

typedef struct {
    Tri_02018e30 *tris;
} TriTbl_02018e30;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_02018e30 *f2658;
} World_02018e30;

typedef struct {
    Vec_02018e30 pos;
    fx32 fc;
    Vec_02018e30 nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_02018e30;

typedef struct {
    u8 pad0[8];
    fx32 f8;
} Param_02018e30;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x10 - 5];
    Vec_02018e30 pos;
    u8 pad1c[0x28 - 0x1c];
    Mtx_02018e30 m;
} Node_02018e30;

struct Obj_02018e30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void SetActive(s32 on);
    Vec_02018e30 pos;     /* 0x04 */
    Mtx_02018e30 m;       /* 0x10 */
    u8 pad34[0x4c - 0x34];
    Node_02018e30 *f4c;
    Mtx_02018e30 m2;      /* 0x50 */
    Vec_02018e30 prev;    /* 0x74 */
    s32 f80;
    s32 f84;
    u16 f88;
    u8 f8a;
};

extern "C" {
extern UnkRand_w13 gRandom;
extern World_02018e30 *gTrack;
extern Param_02018e30 sPickupTuning;
s32 Track_FindNearestPathNode(World_02018e30 *w, const Vec_02018e30 *p);
s32 Track_GetPrevPathNode(World_02018e30 *w, s32 i);
BOOL Track_Raycast(World_02018e30 *w, Vec_02018e30 *start, Vec_02018e30 *dir, s32 a, Hit_02018e30 *hit, fx32 len);
void Entity_SetTrackSection(Obj_02018e30 *o, s32 v);
void VEC_CrossProduct(const Vec_02018e30 *a, const Vec_02018e30 *b, Vec_02018e30 *out);
void VEC_Normalize(const Vec_02018e30 *a, Vec_02018e30 *out);
BOOL Pickup_Place(Obj_02018e30 *o, const Vec_02018e30 *pos, u8 n);
}

#pragma thumb on

static inline void SetV_02018e30(s32 *out, s32 x, s32 y, s32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void FromS16_02018e30(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline void SubV_02018e30(Vec_02018e30 *out, const Vec_02018e30 *a, const Vec_02018e30 *b)
{
    Vec_02018e30 r;
    SetV_02018e30((s32 *)&r, a->x - b->x, a->y - b->y, a->z - b->z);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

static inline void Scale_02018e30(s32 *out, const Vec_02018e30 *v, fx32 s)
{
    fx32 z = FxMul_02018e30(v->z, s);
    fx32 y = FxMul_02018e30(v->y, s);
    fx32 x = FxMul_02018e30(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void AddScaled_02018e30(Vec_02018e30 *out, const Vec_02018e30 *v, fx32 s)
{
    Vec_02018e30 r;
    Scale_02018e30((s32 *)&r, v, s);
    out->x += r.x;
    out->y += r.y;
    out->z += r.z;
}

BOOL Pickup_Place(Obj_02018e30 *o, const Vec_02018e30 *pos, u8 n)
{
    Vec_02018e30 dir;
    Vec_02018e30 start;
    Hit_02018e30 hit;
    Vec_02018e30 up;
    Vec_02018e30 side;
    Mtx_02018e30 m;
    Vec_02018e30 nrm;
    s32 idx;

    o->SetActive(1);
    o->f84 = 0;
    o->f88 = Rand32_w13(&gRandom, 0x10000);
    o->f8a = n;
    idx = Track_FindNearestPathNode(gTrack, pos);
    o->f80 = Track_GetPrevPathNode(gTrack, idx);
    FromS16_02018e30((s32 *)&nrm, gTrack->f2658->tris[idx].n);
    dir.x = -nrm.x;
    dir.y = -nrm.y;
    dir.z = -nrm.z;
    SubV_02018e30(&start, pos, &dir);
    if (!Track_Raycast(gTrack, &start, &dir, 1, &hit, 0x14000)) {
        goto fail;
    }
    Entity_SetTrackSection(o, hit.f20);
    FromS16_02018e30((s32 *)&up, gTrack->f2658->tris[idx].u);
    VEC_CrossProduct(&up, &hit.nrm, &side);
    VEC_Normalize(&side, &side);
    VEC_CrossProduct(&hit.nrm, &side, &up);
    VEC_Normalize(&up, &up);
    m.r[0].x = up.x;
    m.r[0].y = up.y;
    m.r[0].z = up.z;
    m.r[1].x = hit.nrm.x;
    m.r[1].y = hit.nrm.y;
    m.r[1].z = hit.nrm.z;
    m.r[2].x = side.x;
    m.r[2].y = side.y;
    m.r[2].z = side.z;
    hit.pos.x += hit.nrm.x;
    hit.pos.y += hit.nrm.y;
    hit.pos.z += hit.nrm.z;
    {
        Node_02018e30 *nd = o->f4c;
        nd->pos.x = hit.pos.x;
        nd->pos.y = hit.pos.y;
        nd->pos.z = hit.pos.z;
    }
    o->f4c->m = m;
    o->f4c->f4 = 1;
    start = hit.pos;
    AddScaled_02018e30(&start, &hit.nrm, sPickupTuning.f8);
    o->pos = start;
    o->m = m;
    o->m2 = m;
    o->prev = start;
    return TRUE;
fail:
    o->SetActive(0);
    return FALSE;
}

#pragma thumb reset
