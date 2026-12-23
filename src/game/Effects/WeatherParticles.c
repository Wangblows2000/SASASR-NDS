#include <nitro/types.h>
#include "game/Effects/WeatherParticles.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/G3dState.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/Model.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Texture/Texture.h"
#include "game/HUD/Hud.h"
#include "game/Items/Pickup.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/g3d/gecom.h"

typedef struct Cur_0203b9e0 Cur_0203b9e0;
typedef struct Ent_0203b9e0 Ent_0203b9e0;
typedef struct G11c_0203bb9c G11c_0203bb9c;
typedef struct G98_0203bb9c G98_0203bb9c;
typedef struct Mtx_0203bb9c Mtx_0203bb9c;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct Vec_0203bb9c Vec_0203bb9c;

struct Vec_0203bb9c { s32 x, y, z; };

struct Mtx_0203bb9c { s32 m[3][3]; };

struct G11c_0203bb9c {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
};

struct G98_0203bb9c {
    u8 pad0[4];
    u32 f4;
};

struct Ent_0203b9e0 {
    u8 pad0[0x18];
    s32 type;
    u8 pad1c[0x28 - 0x1c];
};

struct Cur_0203b9e0 {
    s32 cur;
    u8 pad4[8];
    Ent_0203b9e0 *tab;
};

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on

static inline void SetU(u32 *out, u32 v)
{
    *out = v;
}

static inline u32 Rand(Random *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    return (u32)(((c->x >> 32) * max) >> 32);
}

UnkStruct_0203b9e0 *WeatherParticles_ctor(UnkStruct_0203b9e0 *p)
{
    s32 i;

    p->f4 = 1;
    p->ff = 1;
    p->f8 = -1;
    p->fc = -1;
    p->fe = 0;
    p->vtbl = WeatherParticles_vtable;
    p->f1a4 = 0;
    p->f1a8 = 0;
    p->f1ac = 0;
    if ((*(Cur_0203b9e0 * *)&gTrackTable)->tab[(*(Cur_0203b9e0 * *)&gTrackTable)->cur].type == 7) {
        NameHash h;
        s32 none;
        SetU((u32 *)&none, -1);
        h.hash = NameHash_FromString(&h, data_02107ea0);
        p->res = ((void * (*)(NameHash, const char *, u32, u32, u32))Texture_Load)(h, data_02107ea8, 6, 0, none);
        p->f1d8 = 1;
    } else {
        NameHash h;
        s32 none;
        SetU((u32 *)&none, -1);
        h.hash = NameHash_FromString(&h, data_02107ea0);
        p->res = ((void * (*)(NameHash, const char *, u32, u32, u32))Texture_Load)(h, data_02107eb4, 6, 0, none);
        p->f1d8 = 0;
    }
    Texture_Upload(p->res);
    for (i = 0; i < 64; i++) {
        p->vec[i].x = Rand(&gRandom, 0x2000) - 0x1000;
        p->vec[i].y = Rand(&gRandom, 0x2000) - 0x1000;
        p->vec[i].z = Rand(&gRandom, 0x2000) - 0x1000;
    }
    p->f1d4 = 0;
    p->f1b0 = 0;
    return p;
}

WeatherParticles *WeatherParticles_dtor(WeatherParticles *p) {
    p->unk_0 = WeatherParticles_vtable;
    if (p->texture != NULL) {
        AssetCache_Release(*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->texture);
    }
    p->unk_0 = Drawable_vtable;
    RenderList_Remove(*(void **)((u8 *)&gRenderList), (Drawable *)p);
    return p;
}

void _ZdlPv(void *);

WeatherParticles *WeatherParticles_deletingDtor(WeatherParticles *p) {
    p->unk_0 = WeatherParticles_vtable;
    if (p->texture != NULL) {
        AssetCache_Release(*(void **)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)p->texture);
    }
    p->unk_0 = Drawable_vtable;
    RenderList_Remove(*(void **)((u8 *)&gRenderList), (Drawable *)p);
    _ZdlPv(p);
    return p;
}

#define FxMul_0203bb9c(a, b) ((fx32)(((u64)(s64)(a) * (u64)(s64)(b) + 0x800ULL) >> 12))

static inline void VecSet_0203bb9c(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_0203bb9c(s32 *o, const Vec_0203bb9c *v, fx32 f)
{
    VecSet_0203bb9c(o, FxMul_0203bb9c(v->x, f), FxMul_0203bb9c(v->y, f), FxMul_0203bb9c(v->z, f));
}

static inline u32 Rand_0203bb9c_(Random *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    return (u32)(((c->x >> 32) * max) >> 32);
}

/* GX vertex-difference word; z is built first and the result goes out by pointer. */
static inline void PackDiff_0203bb9c(u32 *d, fx16 x, fx16 y, fx16 z)
{
    u32 v = (z & 0x3ff) << 20;
    *d = (u32)((x & 0x3ff) | ((y & 0x3ff) << 10)) | v;
}

/* Needed: keeps the "= 0" initialisers alive as separate live ranges, which
   puts the later values of those locals in the lowest spill slots. */
#pragma opt_dead_assignments off
void WeatherParticles_Draw(Obj_0203bb9c *o, s32 dt)
{
    s32 i;
    s32 size;
    fx32 ax, bx;
    u32 uvS, diff0, uvT, uvST, diff1, diff2;
    fx32 ux = 0, uy = 0, uz = 0, rx = 0, ry = 0, rz = 0;
    fx32 ay = 0, az = 0, by = 0, bz = 0;
    fx32 len;
    Mtx_0203bb9c m;
    Vec_0203bb9c d;
    Cols_0203bb9c cols;
    Vec_0203bb9c s;
    Vec_0203bb9c v4;
    Vec_0203bb9c v3;
    Vec_0203bb9c v2;
    Vec_0203bb9c v1;
    Vec_0203bb9c *p;
    fx32 f;

    o->f1d4 += dt * (o->b1d8 ? 0x12 : 0x29);
    if (o->b1d8) {
        o->f1b0 += dt * 0xcd;
        if (o->f1b0 > 0x6488) {
            o->f1b0 -= 0x6488;
        }
        for (i = 0; i < 8; i++) {
            s32 x;
            u16 idx;
            x = o->f1b0;
            x += i * 0xc91;
            idx = (u16)(((s64)x * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
            o->a1b4[i] = FX_Mul(FX_SinCosTable_[(idx >> 4) * 2], 0x148);
        }
    }
    m = (*(Mtx_0203bb9c *)&gCameraBasis);
    ux = m.m[1][0];
    uy = m.m[1][1];
    uz = m.m[1][2];
    rx = m.m[0][0];
    ry = m.m[0][1];
    rz = m.m[0][2];
    VecSet_0203bb9c((s32 *)&s, 0x40000, 0x40000, 0x40000);
    (*(G11c_0203bb9c *)&data_027e011c).f38 = s.x >> 3;
    (*(G11c_0203bb9c *)&data_027e011c).f3c = s.y >> 3;
    (*(G11c_0203bb9c *)&data_027e011c).f40 = s.z >> 3;
    MI_Copy36B(((u8 *)&kMtx33Identity), data_027e0124);
    f = kWeatherParticleParams.distanceUp;
    Scale_0203bb9c((s32 *)&v1, (Vec_0203bb9c *)m.m[1], f);
    f = kWeatherParticleParams.distanceAhead;
    Scale_0203bb9c((s32 *)&v2, (Vec_0203bb9c *)m.m[2], f);
    p = (Vec_0203bb9c *)((*(u8 * *)&gRenderList) + 0x2038);
    VecSet_0203bb9c((s32 *)&v3, p->x + v2.x, p->y + v2.y, p->z + v2.z);
    VecSet_0203bb9c((s32 *)&v4, v3.x + v1.x, v3.y + v1.y, v3.z + v1.z);
    (*(G11c_0203bb9c *)&data_027e011c).f2c = v4.x >> 3;
    (*(G11c_0203bb9c *)&data_027e011c).f30 = v4.y >> 3;
    (*(G11c_0203bb9c *)&data_027e011c).f34 = v4.z >> 3;
    G3dState_Flush();
    NNS_G3dGeFlushBuffer();
    if (o->b1d8) {
        size = 0x10;
        *(vu32 *)0x040004a8 = (o->f20->texAddr >> 3) | 0x58900000;
    } else {
        size = 0x20;
        *(vu32 *)0x040004a8 = (o->f20->texAddr >> 3) | 0x59200000;
    }
    *(vu32 *)0x040004ac = o->f20->plttAddr >> 4;
    *(vu32 *)0x040004c0 = 0xffff;
    *(vu32 *)0x040004c4 = 0;
    {
        G98_0203bb9c *g = (G98_0203bb9c *)gDisplay;
        u32 c = g->f4 + 1;
        g->f4 = c;
        *(vu32 *)0x040004a4 = 0x1f80c0 | ((c % 63) << 24);
    }
    f = kWeatherParticleParams.height;
    ax = FxMul_0203bb9c(ux, f);
    ay = FxMul_0203bb9c(uy, f);
    az = FxMul_0203bb9c(uz, f);
    f = kWeatherParticleParams.width;
    bx = FxMul_0203bb9c(rx, f);
    by = FxMul_0203bb9c(ry, f);
    bz = FxMul_0203bb9c(rz, f);
    p = (Vec_0203bb9c *)((*(u8 * *)&gRenderList) + 0x2038);
    VecSet_0203bb9c((s32 *)&d, -o->f1a4 + p->x, -o->f1a8 + p->y, -o->f1ac + p->z);
    o->f1a4 = p->x;
    o->f1a8 = p->y;
    o->f1ac = p->z;
    len = VEC_Mag((const VecFx32 *)&d);
    if (len) {
        fx32 sc;
        VEC_Normalize((const VecFx32 *)&d, (VecFx32 *)&d);
        sc = FX_Mul(len, kWeatherParticleParams.cameraMoveScale);
        d.x = FxMul_0203bb9c(d.x, sc);
        d.y = FxMul_0203bb9c(d.y, sc);
        d.z = FxMul_0203bb9c(d.z, sc);
        d.y = 0;
    }
    cols = kConfettiColours;
    *(vu32 *)0x04000500 = 1;
    uvS = (u32)(u16)(fx16)(size << 4);
    PackDiff_0203bb9c(&diff0, bx, by, bz);
    uvT = uvS << 16;
    for (i = 0; i < 64; i++) {
        s32 off;
        uvST = uvS | uvT;
        PackDiff_0203bb9c(&diff1, -ax, -ay, -az);
        PackDiff_0203bb9c(&diff2, -bx, -by, -bz);
        o->p[i].y -= (s16)o->f1d4;
        if (o->p[i].y < -0x1000) {
            o->p[i].y = Rand_0203bb9c_(&gRandom, 0x19a) + 0x1000;
            o->p[i].x = Rand_0203bb9c_(&gRandom, 0x2000) - 0x1000;
            o->p[i].z = Rand_0203bb9c_(&gRandom, 0x2000) - 0x1000;
        }
        o->p[i].x -= (s16)d.x;
        if (o->p[i].x > 0x1000) {
            o->p[i].x -= 0x2000;
        }
        if (o->p[i].x < -0x1000) {
            o->p[i].x += 0x2000;
        }
        o->p[i].z -= (s16)d.z;
        if (o->p[i].z > 0x1000) {
            o->p[i].z -= 0x2000;
        }
        if (o->p[i].z < -0x1000) {
            o->p[i].z += 0x2000;
        }
        off = 0;
        if (o->b1d8) {
            *(vu32 *)0x04000480 = cols.c[i & 7];
            off = o->a1b4[i & 7];
        }
        *(vu32 *)0x04000488 = 0;
        {
            fx16 z = off + o->p[i].z;
            fx16 x = off + o->p[i].x;
            *(vu32 *)0x0400048c = (u32)(u16)x | ((u32)(u16)o->p[i].y << 16);
            *(vu32 *)0x0400048c = (u32)(u16)z;
        }
        *(vu32 *)0x04000488 = uvS;
        *(vu32 *)0x040004a0 = diff0;
        *(vu32 *)0x04000488 = uvST;
        *(vu32 *)0x040004a0 = diff1;
        *(vu32 *)0x04000488 = uvT;
        *(vu32 *)0x040004a0 = diff2;
    }
    *(vu32 *)0x04000504 = 0;
    o->f1d4 = 0;
}

#pragma opt_dead_assignments reset
#pragma thumb reset

