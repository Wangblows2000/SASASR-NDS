// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/Collectible.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/Model.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Audio/AudioManager.h"
#include "game/Entities/Entity.h"
#include "game/Items/Pickup.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/MSL/common/printf.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct Blk_0200eba8 Blk_0200eba8;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Param_0200eba8 Param_0200eba8;
typedef struct TriTbl_0200eba8 TriTbl_0200eba8;
typedef struct Tri_0200eba8 Tri_0200eba8;
typedef struct UnkEnt_0200e804 UnkEnt_0200e804;
typedef struct UnkG_0200e804 UnkG_0200e804;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;
typedef struct World_0200eba8 World_0200eba8;

struct UnkEnt_0200e804 {
    u8 pad0[0x18];
    s32 type;
    u8 pad1c[0x28 - 0x1c];
};

struct UnkG_0200e804 {
    s32 cur;
    u8 pad4[8];
    UnkEnt_0200e804 *tab;
};

struct Tri_0200eba8 {
    u8 pad0[0xc];
    s16 n[3];
    u8 pad12[0x20 - 0x12];
};

struct TriTbl_0200eba8 {
    Tri_0200eba8 *tris;
};

struct World_0200eba8 {
    u8 pad0[0x2658];
    TriTbl_0200eba8 *f2658;
};

struct Blk_0200eba8 {
    u32 w[9];
};

struct Param_0200eba8 {
    u8 pad0[4];
    fx32 f4;
    fx32 f8;
};

extern "C" void _ZdlPv(void *p);

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline void SetFlags_0200e804(Model *m, u8 a, u8 b)
{
    m->boundsUseRotation = a;
    m->boundsUseScale = b;
}

static inline void VecCopy_0200e804(const VecFx32 *a, VecFx32 *b)
{
    b->x = a->x;
    b->y = a->y;
    b->z = a->z;
}

#pragma thumb on

BOOL Collectible_Init(UnkObj_0200e804 *o)
{
    char buf[0x18];
    VecFx32 v;
    NameHash h1;
    NameHash h2;
    s32 type;

    Entity_Init((Entity *)o);
    o->f50 = 0xacbe93e0;
    type = (*(UnkG_0200e804 * *)&gTrackTable)->tab[(*(UnkG_0200e804 * *)&gTrackTable)->cur].type;
    if (type == 1) {
        sprintf(buf, data_02103e24, Rand32_w13(&gRandom, 7) + 1);
        o->f50 = 0x65394dad;
    } else if (type == 0 || type == 5 || type == 4 || type == 9) {
        STD_CopyString(buf, data_02103e2c);
        o->f50 = 0xacbe93e0;
    } else if (type == 6 || type == 10) {
        STD_CopyString(buf, data_02103e34);
        o->f50 = 0xe5a9dc40;
    } else if (type == 3) {
        STD_CopyString(buf, data_02103e3c);
        o->f50 = 0xc9dbd4b0;
    } else if (type == 2 || type == 8) {
        STD_CopyString(buf, data_02103e40);
        o->f50 = 0x3bc0714b;
    } else {
        STD_CopyString(buf, data_02103e34);
        o->f50 = 0xe5a9dc40;
    }
    h1.hash = NameHash_FromString(&h1, (const s8 *)data_02103e48);
    ResourceManager_LoadPackage(gResourceManager, h1, data_02103e50);
    h2.hash = NameHash_FromString(&h2, (const s8 *)data_02103e48);
    Entity_LoadModel((UnkStruct_0200efb4 *)o, h2, (s32)buf, 1);
    RenderList_Add((s32)gRenderList, (u8 *)o->f40, 1);
    o->f40->drawRange = 0x333;
    SetFlags_0200e804(o->f40, 0, 1);
    o->f40->unk_e = 0;
    o->f54 = sCollectibleCount * 4000;
    sCollectibleCount++;
    v.x = 0x1800;
    v.y = 0x1800;
    v.z = 0x1800;
    VecCopy_0200e804((VecFx32 *)&v, &o->scale);
    return TRUE;
}

struct UnkObj_0200e97c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(UnkObj_0200e97c *);
};

extern "C" {

s32 Collectible_PostInit(UnkObj_0200e97c *p) {
    p->v16();
    (*(UnkObj_0200e97c **)(*(u8 **)((u8 *)&gRace) + 0x60))->v21(p);
    return 1;
}

}

void GameMode_OnCollectibleCreated(void) {
}

UnkStruct_0200e9a0 *Collectible_dtor(UnkStruct_0200e9a0 *p) {
    NameHash h;
    p->vt = Collectible_vtable;
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = (UnkObj_0200e9a0 *)NULL;
    h.hash = NameHash_FromString(&h, (const s8 *)data_02103e48);
    ResourceManager_UnloadPackage(gResourceManager, h);
    sCollectibleCount = 0;
    Entity_dtorBase((u8 *)p);

    return p;
}

UnkStruct_0200e9ec *Collectible_deletingDtor(UnkStruct_0200e9ec *p) {
    NameHash h;
    p->vt = Collectible_vtable;
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = (UnkObj_0200e9ec *)NULL;
    h.hash = NameHash_FromString(&h, (const s8 *)data_02103e48);
    ResourceManager_UnloadPackage(gResourceManager, h);
    sCollectibleCount = 0;
    Entity_dtorBase((u8 *)p);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset

struct Mgr_0200ea3c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void Hit(Racer *r, Obj_0200ea3c *o);
};

struct G_0200ea3c_Collectible_Update {
    u8 pad0[0x60];
    Mgr_0200ea3c *f60;
    u8 pad64[0x774 - 0x64];
    s32 n;
};

#define ABS_0200ea3c(x) ((x) < 0 ? -(x) : (x))
#define MAX_0200ea3c(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 Mul_0200ea3c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSet_0200ea3c(VecFx32 *v, fx32 x, fx32 y, fx32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void VecAdd_0200ea3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out)
{
    VecSet_0200ea3c(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

#pragma thumb on

void Collectible_Update(Obj_0200ea3c *o)
{
    VecFx32 p;
    VecFx32 sc;
    fx32 s;
    s32 i;
    s32 n;
    Racer *r;
    fx32 dx;
    fx32 dy;
    fx32 dz;

    if (!o->f40->f4) {
        return;
    }
    o->f54 += 1000;
    s = FX_SinCosTable_[(o->f54 >> 4) * 2] + 0x800;
    VecSet_0200ea3c((VecFx32 *)&sc, Mul_0200ea3c(o->amp.x, s), Mul_0200ea3c(o->amp.y, s), Mul_0200ea3c(o->amp.z, s));
    VecAdd_0200ea3c(&o->base, (VecFx32 *)&sc, (VecFx32 *)&p);
    o->pos = p;
    n = (*(G_0200ea3c_Collectible_Update * *)&gRace)->n;
    for (i = 0; i < n; i++) {
        r = gRacers[i];
        if (*((u8 *)r + 0xacc) == 0) {
            dx = o->base.x - r->base.pos.x;
            dx = ABS_0200ea3c(dx);
            dy = o->base.y - r->base.pos.y;
            dy = ABS_0200ea3c(dy);
            dz = o->base.z - r->base.pos.z;
            dz = ABS_0200ea3c(dz);
            if (MAX_0200ea3c(dx, MAX_0200ea3c(dy, dz)) < 0x1e000) {
                AudioManager_PlayEffect2D(gAudioManager, (void *)o->f50);
                ((void (*)(void *, s32, s32))RacerCounters_Add)((u8 *)r + 0x7b4, 8, 1);
                (*(G_0200ea3c_Collectible_Update * *)&gRace)->f60->Hit(r, o);
                o->f40->f4 = 0;
                return;
            }
        }
    }
}

void GameMode_OnCollectibleCollected(void) {
}

void Collectible_RespawnAt(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)((u8 *)p1 + 0x8);
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x4) = 1;
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x40))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x40), 1);
}

#pragma thumb reset

static inline fx32 FxMul_0200eba8(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct UnkStruct_0200eba8 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38(s32 a);

    VecFx32 pos;
    Blk_0200eba8 f10;
    u8 pad34[0x58 - 0x34];
    VecFx32 f58;
    VecFx32 f64;
};

#pragma thumb on

static inline void Scale_0200eba8(s32 *out, const VecFx32 *v, fx32 s)
{
    fx32 z = FxMul_0200eba8(v->z, s);
    fx32 y = FxMul_0200eba8(v->y, s);
    fx32 x = FxMul_0200eba8(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0200eba8(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void FromS16_0200eba8(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline void Neg2_0200eba8(s32 *out, const VecFx32 *v)
{
    out[0] = -v->x;
    out[1] = -v->y;
    out[2] = -v->z;
}

void Collectible_PlaceAboveTrack(UnkStruct_0200eba8 *self)
{
    World_0200eba8 **wp = (World_0200eba8 **)&gTrack;
    VecFx32 dir;
    VecFx32 start;
    RayHit hit;
    VecFx32 n;
    VecFx32 t;
    VecFx32 s1;
    VecFx32 s2;
    Tri_0200eba8 *tri;
    s32 idx;

    idx = Track_FindNearestPathNode((Track *)*wp, (Vec_020339e8 *)&self->pos);
    tri = &(*wp)->f2658->tris[idx];
    {
        const s16 *p = tri->n;
        FromS16_0200eba8((s32 *)&n, p);
    }
    Neg2_0200eba8((s32 *)&dir, &n);
    Sub_0200eba8((s32 *)&t, &self->pos, &dir);
    start = t;
    if (!Track_Raycast((World_01ffe080_Track_Raycast *)*wp, (const Vec_01ffe080 *)&start, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0x3c000)) {
        goto fail;
    }
    Entity_SetTrackSection((u8 *)self, hit.section);
    start = hit.pos;
    Scale_0200eba8((s32 *)&s1, &hit.normal, (*(Param_0200eba8 *)&kCollectibleTuning).f8);
    start.x += s1.x;
    start.y += s1.y;
    start.z += s1.z;
    self->pos = start;
    self->f58 = start;
    Scale_0200eba8((s32 *)&s2, &hit.normal, (*(Param_0200eba8 *)&kCollectibleTuning).f4);
    self->f64 = s2;
    self->f10 = (*(Blk_0200eba8 *)&kMtx33Identity);
    return;
fail:
    self->v38(0);
}

void Collectible_GetTypeHash(NameHash *out) {
    if (!(sCollectibleTypeHashGuard & 1)) {
        sCollectibleTypeHash.hash = NameHash_FromString(&sCollectibleTypeHash, (const s8 *)data_02103dcc);
        sCollectibleTypeHashGuard |= 1;
    }
    *out = sCollectibleTypeHash;
}

#pragma thumb reset

