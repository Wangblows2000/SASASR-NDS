// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Items/Pickup.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Math/Vector.h"
#include "engine/Model/Model.h"
#include "engine/Resource/ParamFile.h"
#include "engine/Resource/ResourceManager.h"
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/ScriptSystem.h"
#include "game/Params/RaceParams.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/MSL/common/printf.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Ctx_02018b74 Ctx_02018b74;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Mtx_02018e30 Mtx_02018e30;
typedef struct Node_02018e30 Node_02018e30;
typedef struct Node_02019090 Node_02019090;
typedef struct Param_02018e30 Param_02018e30;
typedef struct Param_02019090 Param_02019090;
typedef struct UnkStruct_027e0064_Pickup_deletingDtor UnkStruct_027e0064_Pickup_deletingDtor;
typedef struct UnkStruct_027e0064_Pickup_dtor UnkStruct_027e0064_Pickup_dtor;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

struct Mtx_02018e30 {
    VecFx32 r[3];
};

struct Param_02018e30 {
    u8 pad0[8];
    fx32 f8;
};

struct Node_02018e30 {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x10 - 5];
    VecFx32 pos;
    u8 pad1c[0x28 - 0x1c];
    Mtx_02018e30 m;
};

struct Ctx_02018b74 {
    u8 pad0[0xb08];
    s32 mode;
    s32 count;
};

struct Node_02019090 {
    u8 pad0[4];
    u8 f4;
};

struct Param_02019090 {
    fx32 f0;
    fx32 f4;
};

struct UnkStruct_027e0064_Pickup_deletingDtor { u8 pad0[0xb18]; u32 fb18; };

struct UnkStruct_027e0064_Pickup_dtor { u8 pad0[0xb18]; u32 fb18; };

extern "C" void _ZdlPv(void *p);

#pragma thumb on
BOOL Pickup_FiresOnPress(int id) {
    BOOL r = TRUE;
    switch (id) {
    case 6:
    case 8:
    case 12:
    case 14:
    case 0x1d:
        r = FALSE;
        break;
    }
    return r;
}

void Pickup_GetTopSpeedScale(fx32 *out, int id) {
    *out = 0x1000;
    switch (id) {
    case 0x14:
        *out = 0x14cd;
        break;
    case 0x17:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1d:
    case 0x1f:
        *out = 0x119a;
        break;
    }
}

BOOL Pickup_IsAllStar(s32 x)
{
    if (x == 0x12 || (x >= 0x14 && x < 0x21)) {
        return TRUE;
    }
    return FALSE;
}

s32 Pickup_IsAllStarAttack(s32 p0) {
    if ((s32)p0 > 0x15) {
        if ((s32)p0 < 0x21) {
            return 1;
        }
    }
    return 0;
}

BOOL Pickup_CanFireBackwards(int id) {
    BOOL r = FALSE;
    switch (id) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
        r = TRUE;
        break;
    }
    return r;
}

extern "C" {

static inline void SetVec(UnkSub4c_02018aa8 *d, const s32 *s)
{
    d->f1c.x = s[0];
    d->f1c.y = s[1];
    d->f1c.z = s[2];
}

static inline void SetScale(UnkStruct_02018aa8 *p, s32 s)
{
    UnkVec_02018aa8 v;
    v.x = s;
    v.y = s;
    v.z = s;
    SetVec(p->f4c, (s32 *)&v);
}

BOOL Pickup_Init(UnkStruct_02018aa8 *p)
{
    NameHash h1;
    NameHash h2;
    UnkSub4c_02018aa8 *q;

    Entity_Init((Entity *)p);
    if (*(s32 *)((*(u8 * *)&gGameData) + 0xb18) == 0) {
        return FALSE;
    }
    Race_AddPickup((s32)gRace, (s32)p);
    h1.hash = NameHash_FromString(&h1, (const s8 *)data_02104814);
    ResourceManager_LoadPackage(gResourceManager, h1, (const char *)data_0210481c);
    h2.hash = NameHash_FromString(&h2, (const s8 *)data_02104814);
    Entity_LoadModel((UnkStruct_0200efb4 *)p, h2, (s32)data_0210482c, 1);
    RenderList_Add((s32)gRenderList, (u8 *)p->f40, 1);
    p->f40->drawRange = 0x11f;
    {
        Model *s = p->f40;
        s->boundsUseRotation = 0;
        s->boundsUseScale = 0;
    }
    p->f40->unk_e = 1;
    p->f84 = 0;
    Entity_CreateShadow((u8 *)p);
    q = p->f4c;
    q->f4c = 0;
    q->f50 = 0xc;
    SetScale(p, 0xc000);
    return TRUE;
}

}

BOOL Pickup_PostInit(u8 *obj) {
    char name[16];
    char row[8];
    void *res;
    s32 count;
    void *tbl;
    void *node;
    s32 i;
    s32 c;

    Pickup_Place((Obj_02018e30 *)obj, (const VecFx32 *)(obj + 4), 1);
    if (sPickupFrequency[0][0] != 0) {
        goto end;
    }
    res = (void *)RaceParams_GetPickupRoot((s32)gRaceParams);
    count = (*(Ctx_02018b74 * *)&gGameData)->count;
    if ((*(Ctx_02018b74 * *)&gGameData)->mode == 14) {
        c = 'B';
    } else {
        c = (s8)(count + '0');
    }
    sprintf(name, data_02104834, c);
    tbl = ParamFile_FindTable((ParamFile *)res, name);
    for (i = 0; i < count; i++) {
        sprintf(row, data_02104840, i + 1);
        node = ParamTable_FindRow((ParamTable *)tbl, row);
        sPickupFrequency[1][i] = ParamRow_GetInt((ParamRow *)node, data_02104844, 0);
        sPickupFrequency[2][i] = ParamRow_GetInt((ParamRow *)node, data_0210484c, 0);
        sPickupFrequency[3][i] = ParamRow_GetInt((ParamRow *)node, data_0210485c, 0);
        sPickupFrequency[4][i] = ParamRow_GetInt((ParamRow *)node, data_02104864, 0);
        sPickupFrequency[5][i] = ParamRow_GetInt((ParamRow *)node, data_02104870, 0);
        sPickupFrequency[6][i] = ParamRow_GetInt((ParamRow *)node, data_02104878, 0);
        sPickupFrequency[7][i] = ParamRow_GetInt((ParamRow *)node, data_02104888, 0);
        sPickupFrequency[8][i] = ParamRow_GetInt((ParamRow *)node, data_02104890, 0);
        sPickupFrequency[9][i] = ParamRow_GetInt((ParamRow *)node, data_021048a0, 0);
        sPickupFrequency[10][i] = ParamRow_GetInt((ParamRow *)node, data_021048b0, 0);
        sPickupFrequency[11][i] = ParamRow_GetInt((ParamRow *)node, data_021048bc, 0);
        sPickupFrequency[12][i] = ParamRow_GetInt((ParamRow *)node, data_021048c4, 0);
        sPickupFrequency[13][i] = ParamRow_GetInt((ParamRow *)node, data_021048d4, 0);
        sPickupFrequency[14][i] = ParamRow_GetInt((ParamRow *)node, data_021048dc, 0);
        sPickupFrequency[15][i] = ParamRow_GetInt((ParamRow *)node, data_021048e8, 0);
        sPickupFrequency[16][i] = 0;
        sPickupFrequency[17][i] = 0;
    }
    {
        s32 j;
        for (j = 0; j < count; j++) {
            s32 sum = 0;
            s32 k;
            for (k = 1; k <= 17; k++) {
                sum += sPickupFrequency[k][j];
            }
            sPickupFrequency[0][j] = sum;
        }
    }
end:
    return TRUE;
}

UnkStruct_02018d60 *Pickup_dtor(UnkStruct_02018d60 *p) {
    NameHash h;
    p->vt = Pickup_vtable;
    (*(u8 *)sPickupFrequency) = 0;
    if ((*(UnkStruct_027e0064_Pickup_dtor * *)&gGameData)->fb18 != 0) {
        if (p->f40 != NULL) {
            p->f40->vt[1](p->f40);
        }
        p->f40 = (UnkObj_02018d60 *)NULL;
        h.hash = NameHash_FromString(&h, (const s8 *)data_02104814);
        ResourceManager_UnloadPackage(gResourceManager, h);
    }
    Entity_dtorBase((u8 *)p);
    return p;
}

UnkStruct_02018dc4 *Pickup_deletingDtor(UnkStruct_02018dc4 *p) {
    NameHash h;
    p->vt = Pickup_vtable;
    (*(u8 *)sPickupFrequency) = 0;
    if ((*(UnkStruct_027e0064_Pickup_deletingDtor * *)&gGameData)->fb18 != 0) {
        if (p->f40 != NULL) {
            p->f40->vt[1](p->f40);
        }
        p->f40 = (UnkObj_02018dc4 *)NULL;
        h.hash = NameHash_FromString(&h, (const s8 *)data_02104814);
        ResourceManager_UnloadPackage(gResourceManager, h);
    }
    Entity_dtorBase((u8 *)p);
    _ZdlPv(p);
    return p;
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline fx32 FxMul_02018e30(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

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
    VecFx32 pos;     /* 0x04 */
    Mtx_02018e30 m;       /* 0x10 */
    u8 pad34[0x4c - 0x34];
    Node_02018e30 *f4c;
    Mtx_02018e30 m2;      /* 0x50 */
    VecFx32 prev;    /* 0x74 */
    s32 f80;
    s32 f84;
    u16 f88;
    u8 f8a;
};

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

static inline void SubV_02018e30(VecFx32 *out, const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 r;
    SetV_02018e30((s32 *)&r, a->x - b->x, a->y - b->y, a->z - b->z);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

static inline void Scale_02018e30(s32 *out, const VecFx32 *v, fx32 s)
{
    fx32 z = FxMul_02018e30(v->z, s);
    fx32 y = FxMul_02018e30(v->y, s);
    fx32 x = FxMul_02018e30(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void AddScaled_02018e30(VecFx32 *out, const VecFx32 *v, fx32 s)
{
    VecFx32 r;
    Scale_02018e30((s32 *)&r, v, s);
    out->x += r.x;
    out->y += r.y;
    out->z += r.z;
}

BOOL Pickup_Place(Obj_02018e30 *o, const VecFx32 *pos, u8 n)
{
    VecFx32 dir;
    VecFx32 start;
    RayHit hit;
    VecFx32 up;
    VecFx32 side;
    Mtx_02018e30 m;
    VecFx32 nrm;
    s32 idx;

    o->SetActive(1);
    o->f84 = 0;
    o->f88 = Rand32_w13(&gRandom, 0x10000);
    o->f8a = n;
    idx = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)pos);
    o->f80 = Track_GetPrevPathNode(gTrack, idx);
    FromS16_02018e30((s32 *)&nrm, gTrack->path->nodes[idx].up);
    dir.x = -nrm.x;
    dir.y = -nrm.y;
    dir.z = -nrm.z;
    SubV_02018e30(&start, pos, &dir);
    if (!Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&start, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0x14000)) {
        goto fail;
    }
    Entity_SetTrackSection((u8 *)o, hit.section);
    FromS16_02018e30((s32 *)&up, gTrack->path->nodes[idx].side);
    VEC_CrossProduct(&up, &hit.normal, &side);
    VEC_Normalize(&side, &side);
    VEC_CrossProduct(&hit.normal, &side, &up);
    VEC_Normalize(&up, &up);
    m.r[0].x = up.x;
    m.r[0].y = up.y;
    m.r[0].z = up.z;
    m.r[1].x = hit.normal.x;
    m.r[1].y = hit.normal.y;
    m.r[1].z = hit.normal.z;
    m.r[2].x = side.x;
    m.r[2].y = side.y;
    m.r[2].z = side.z;
    hit.pos.x += hit.normal.x;
    hit.pos.y += hit.normal.y;
    hit.pos.z += hit.normal.z;
    {
        Node_02018e30 *nd = o->f4c;
        nd->pos.x = hit.pos.x;
        nd->pos.y = hit.pos.y;
        nd->pos.z = hit.pos.z;
    }
    o->f4c->m = m;
    o->f4c->f4 = 1;
    start = hit.pos;
    AddScaled_02018e30(&start, &hit.normal, (*(Param_02018e30 *)&sPickupTuning).f8);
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

static inline fx32 FxMul_02019090(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_02019090 {
    fx32 x, y, z;
    Vec_02019090() {}
    Vec_02019090 &operator=(const Vec_02019090 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Mtx_02019090_Pickup_Update {
    Vec_02019090 r[3];
};

struct Racer_02019090_Pickup_Update {
    u8 pad0[4];
    Vec_02019090 pos;
    u8 pad10[0xacc - 0x10];
    u8 facc;
};

struct Obj_02019090 {
    virtual void v0();
    Vec_02019090 pos;     /* 0x04 */
    Mtx_02019090_Pickup_Update m;       /* 0x10 */
    Vec_02019090 scale;   /* 0x34 */
    Node_02019090 *f40;
    u8 pad44[0x4c - 0x44];
    Node_02019090 *f4c;
    Mtx_02019090_Pickup_Update m2;      /* 0x50 */
    Vec_02019090 prev;    /* 0x74 */
    s32 f80;
    s32 f84;
    u16 f88;
    u8 f8a;
};

#pragma thumb on

static inline void Scale_02019090(s32 *out, const Vec_02019090 *v, fx32 s)
{
    fx32 z = FxMul_02019090(v->z, s);
    fx32 y = FxMul_02019090(v->y, s);
    fx32 x = FxMul_02019090(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_02019090(s32 *out, const Vec_02019090 *a, const Vec_02019090 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline const Vec_02019090 *Row_02019090(const Mtx_02019090_Pickup_Update *m, s32 i)
{
    return &m->r[i];
}

static inline fx32 Abs_02019090(fx32 a)
{
    return a < 0 ? -a : a;
}

#define MAX_02019090(a, b) ((a) >= (b) ? (a) : (b))

void Pickup_Update(Obj_02019090 *o)
{
    Vec_02019090 sum;
    Vec_02019090 b;
    Vec_02019090 a;
    Vec_02019090 sc;

    if (o->f84 == 0) {
        fx32 s;
        s32 i;
        s32 n;

        o->f88 += 0x29a;
        s = FX_SinCosTable_[(o->f88 >> 4) * 2] + 0x1000;
        Scale_02019090((s32 *)&a, Row_02019090(&o->m2, 1), (*(Param_02019090 *)&sPickupTuning).f4);
        Scale_02019090((s32 *)&b, &a, s);
        Add_02019090((s32 *)&sum, &o->prev, &b);
        o->pos = sum;
        if (o->f40->f4 == 0) {
            return;
        }
        n = gRace->racerCount;
        for (i = 0; i < n; i++) {
            Racer_02019090_Pickup_Update *e = (Racer_02019090_Pickup_Update *)gRacers[i];
            if (e->facc == 0) {
                fx32 dx = Abs_02019090(o->prev.x - e->pos.x);
                fx32 dy = Abs_02019090(o->prev.y - e->pos.y);
                fx32 dz = Abs_02019090(o->prev.z - e->pos.z);
                if (MAX_02019090(dx, MAX_02019090(dy, dz)) < 0x28000) {
                    Pickup_Collect((Pickup *)o, (Racer *)e);
                    o->f4c->f4 = 0;
                    o->f84 = 0x3c;
                    return;
                }
            }
        }
        return;
    }
    if (o->f8a != 0) {
        if (--o->f84 == 0) {
            o->f40->f4 = 1;
            o->f4c->f4 = 1;
            o->f84 = 0;
            return;
        }
        if (o->f84 < 0x1e) {
            o->scale = (*(Vec_02019090 *)gVecOne);
            o->f40->f4 = (o->f84 & 4) ? 1 : 0;
            o->f4c->f4 = (o->f84 & 4) ? 1 : 0;
            return;
        }
        if (o->f84 > 0x32) {
            const Vec_02019090 &v = o->scale;
            Scale_02019090((s32 *)&sc, &v, (*(Param_02019090 *)&sPickupTuning).f0);
            o->scale = sc;
            return;
        }
        o->f40->f4 = 0;
        return;
    }
    o->f40->f4 = 0;
}

#pragma thumb reset

