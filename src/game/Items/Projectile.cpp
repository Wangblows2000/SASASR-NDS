// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Items/Projectile.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Trail.h"
#include "engine/Math/Math.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Resource/AssetCache.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Items/Pickup.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Data_0201d894 Data_0201d894;
typedef struct Ent_0201cf58 Ent_0201cf58;
typedef struct Fx_0201f070 Fx_0201f070;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Obj58_0201d894 Obj58_0201d894;
typedef struct SVec_0201cf58 SVec_0201cf58;
typedef struct Sub_0201d110 Sub_0201d110;
typedef struct UnkAnm_0201cccc UnkAnm_0201cccc;
typedef struct UnkG_02104a24 UnkG_02104a24;
typedef struct UnkSlot_0201cccc UnkSlot_0201cccc;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkStruct_0201e234_Projectile_UpdateDropped UnkStruct_0201e234_Projectile_UpdateDropped;
typedef struct UnkSub_0201cccc UnkSub_0201cccc;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct W121Fx W121Fx;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

struct UnkG_02104a24 {
    u8 pad0[0x7c];
    u32 f7c;
};

struct UnkSub_0201cccc {
    u8 pad0[0xd];
    u8 fd;
};

struct UnkSlot_0201cccc {
    UnkSub_0201cccc *p;
    u32 f4;
};

struct UnkAnm_0201cccc {
    u8 pad0[0x14];
    UnkSlot_0201cccc *slots;
    u32 cur;
};

struct SVec_0201cf58 { s16 v[3]; };

struct Ent_0201cf58 {
    u8 pad0[0xc];
    SVec_0201cf58 pos;
    u8 pad12[0x20 - 0x12];
};

struct Sub_0201d110 {
    u8 pad0[0x94];
    s32 f94;
};

struct Obj58_0201d894 {
    u8 pad0[0xc];
    struct {
        u8 pad0[4];
        s32 f4;
    } *fc;
};

struct Data_0201d894 {
    u8 pad[0x1c];
    fx32 f1c;
    fx32 f20;
    fx32 f24;
    fx32 f28;
};

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

struct UnkVec_0201cccc {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkVec_0201cccc() {}
    UnkVec_0201cccc(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    UnkVec_0201cccc(const UnkVec_0201cccc &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkId_0201cccc {
    u32 v;
    UnkId_0201cccc() {}
    u32 Get() const { return v; }
};

struct UnkOwner_0201cccc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    UnkId_0201cccc GetId() { UnkId_0201cccc r; ((void (*)(UnkId_0201cccc *, void *))(*(void ***)this)[4])(&r, this); return r; }
    u8 pad4[0xa80 - 4];
    Random rng;
    u32 Rand(u32 max) {
        rng.x = rng.mul * rng.x + rng.add;
        if (max == 0) {
            return (u32)(rng.x >> 32);
        }
        return (u32)(((rng.x >> 32) * max) >> 32);
    }
};

struct UnkObj_0201cccc_Projectile_InitModel {
    u8 pad0[0x34];
    fx32 f34;
    fx32 f38;
    fx32 f3c;
    UnkAnm_0201cccc *f40;
    u8 pad44[0x50 - 0x44];
    UnkOwner_0201cccc *f50;
    u8 pad54[0x58 - 0x54];
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u8 f68;
    u8 pad69[0x6c - 0x69];
    void *f6c;
    u8 pad70[0x88 - 0x70];
    u32 f88;
    u8 pad8c[0x94 - 0x8c];
    u32 f94;
    u8 pad98[0xa0 - 0x98];
    s32 fa0;
    u8 pada4[0xac - 0xa4];
    s32 fac;
    u8 padb0[0xcc - 0xb0];
    u32 fcc;
    s32 fd0;
};

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline void Spin(UnkObj_0201cccc_Projectile_InitModel *o) {
    BOOL neg;
    if (o->f50 != NULL) {
        u32 id = o->f50->GetId().Get();
        if (id == (*(UnkG_02104a24 *)&sProjectileTuning).f7c) {
            o->fac = o->f50->Rand(0x200);
            neg = (o->f50->Rand(100) > 50) ? TRUE : FALSE;
        } else {
            o->fac = Rand32_w13(&gRandom, 0x200);
            neg = (Rand32_w13(&gRandom, 100) > 50) ? TRUE : FALSE;
        }
        if (o->fa0 == 10) {
            o->fac += 0x400;
        } else {
            o->fac += 0x200;
        }
        if (neg) {
            o->fac = -o->fac;
        }
    }
}

#pragma thumb on
extern "C" void Projectile_InitModel(UnkObj_0201cccc_Projectile_InitModel *o) {
    ProjectileType *e;
    int i;
    s32 key;
    u32 r;

    o->f88 = 0;
    o->f94 = 0x78;
    o->fcc = 0;
    key = o->fa0;
    for (i = 0; i < 0x15; i++) {
        if (key == sProjectileTypes[(u32)i].kind) {
            e = &sProjectileTypes[i];
            goto found;
        }
    }
    e = 0;
found:
    {
        UnkVec_0201cccc sc(e->scale, e->scale, e->scale);
        *(UnkVec_0201cccc *)&o->f34 = *(UnkVec_0201cccc *)&sc;
    }
    o->f40->cur = e->model;
    o->f40->slots[o->f40->cur].p->fd = 1;
    Trail_Reset((Trail *)o->f6c);
    if ((*(UnkStruct_Handle4 *)&e->textureAnim).v != -1) {
        r = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_Load)(Hash(data_02104e48), (*(UnkStruct_Handle4 *)&e->textureAnim), None(), 1);
        o->f58 = r;
        o->f5c = 0;
        o->f60 = 0x1000;
        o->f64 = r;
        o->f68 = 1;
        Model_AttachAnim((u8 *)o->f40, (s32)&o->f5c);
        o->fd0 = 0;
    } else {
        o->fd0 = -1;
    }
    Spin(o);
}

void Projectile_SetVisible(UnkStruct_0201cec4 *p, int v) {
    ProjectileType *e;
    s32 id;
    int i;
    if (p->fa0 == 9) p->b70 = v;
    ((void (*)(UnkStruct_0201cec4 *, int))Entity_SetVisible)(p, v);
    id = p->fa0;
    for (i = 0; i < 0x15; i++) {
        if (id == sProjectileTypes[(u32)i].kind) {
            e = &sProjectileTypes[i];
            goto found;
        }
    }
    e = (ProjectileType *)NULL;
found:
    if (e->trailLength > 0) {
        p->f6c->b4 = v;
        p->f6c->f1a0 = e->trailLength;
    } else {
        p->f6c->b4 = 0;
    }
    if (v == 0 && p->fd0 >= 0) {
        Model_DetachAnim((Model *)p->f40, p->f5c);
        if (p->f58 != NULL) AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)p->f58);
        p->f58 = NULL;
        p->fd0 = -1;
    }
}
#pragma thumb reset

struct Vec_0201cf58 {
    s32 x, y, z;
    Vec_0201cf58() {}
    Vec_0201cf58(s32 ax, s32 ay, s32 az) : x(ax), y(ay), z(az) {}
};

struct Key_0201cf58 {
    s32 v;
    Key_0201cf58() {}
    bool operator==(const Key_0201cf58 &o) const { return v == o.v; }
};

struct Obj50_0201cf58 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    Key_0201cf58 GetKey() { Key_0201cf58 r; ((void (*)(Key_0201cf58 *, void *))(*(void ***)this)[4])(&r, this); return r; }
};

struct UnkStruct_0201cf58_Projectile_InitMotion {
    u8 pad0[4];
    Vec_0201cf58 f4;
    u8 pad10[0x50 - 0x10];
    Obj50_0201cf58 *f50;
    u8 pad54[0x84 - 0x54];
    s32 f84;
    s32 f88;
    s32 f8c;
    s32 f90;
    u8 pad94[0x9c - 0x94];
    s32 f9c;
    s32 fa0;
    u8 pada4[0xb0 - 0xa4];
    Vec_0201cf58 fb0;
    u8 padbc[0xd8 - 0xbc];
    s32 fd8;
    u8 fdc;
};

typedef struct {
    u8 pad[0x7c];
    Key_0201cf58 f7c;
} Data_02104a24_Projectile_InitMotion;

#pragma thumb on

static inline const SVec_0201cf58 *GetPos_0201cf58(s32 idx)
{
    return &(**(Ent_0201cf58 ***)((*(u8 * *)&gTrack) + 0x2658))[idx].pos;
}

static inline void ToVec_0201cf58(s32 *d, const SVec_0201cf58 *s)
{
    d[0] = s->v[0];
    d[1] = s->v[1];
    d[2] = s->v[2];
}

void Projectile_InitMotion(UnkStruct_0201cf58_Projectile_InitMotion *o)
{
    Vec_0201cf58 v3;
    Vec_0201cf58 v2;
    s32 d;

    o->f84 = 0x14000;
    o->f8c = 0x99a;
    o->fd8 = 0;
    switch (o->f90) {
    case 4:
        o->f9c = Track_FindNearestPathNode((Track *)(*(u8 * *)&gTrack), (Vec_020339e8 *)&o->f4);
        if (o->f50->GetKey() == (*(Data_02104a24_Projectile_InitMotion *)&sProjectileTuning).f7c) {
            o->f84 = *(s32 *)((u8 *)o->f50 + 0x8c4);
        }
        break;
    case 3:
        o->f9c = Track_FindNearestPathNode((Track *)(*(u8 * *)&gTrack), (Vec_020339e8 *)&o->f4);
        ToVec_0201cf58((s32 *)&v3, GetPos_0201cf58(o->f9c));
        o->fb0 = v3;
        o->f84 = 0x19000;
        break;
    case 0:
        o->f84 = 0;
        break;
    case 5:
        o->f84 = 0;
        break;
    case 2:
        o->f9c = Track_FindNearestPathNode((Track *)(*(u8 * *)&gTrack), (Vec_020339e8 *)&o->f4);
        ToVec_0201cf58((s32 *)&v2, GetPos_0201cf58(o->f9c));
        o->fb0 = v2;
        o->f84 = 0x1e000;
        if (o->f50->GetKey() == (*(Data_02104a24_Projectile_InitMotion *)&sProjectileTuning).f7c) {
            d = *(s32 *)((u8 *)o->f50 + 0x8c4);
            if (*((u8 *)o->f50 + 0xa78)) {
                d = -d;
            }
            if (o->fdc) {
                d = -d;
            }
            o->f84 += d;
        }
        o->f8c = 0x1333;
        break;
    case 1:
        o->f9c = Track_FindNearestPathNode((Track *)(*(u8 * *)&gTrack), (Vec_020339e8 *)&o->f4);
        o->f84 = 0x14000 >> 2;
        o->fd8 = 10;
        if (o->fa0 == 15) {
            o->fd8 = 20;
        }
        break;
    }
}
#pragma thumb reset

static inline fx32 FxMul_0201d110(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201d110 {
    fx32 x, y, z;
    Vec_0201d110() {}
    Vec_0201d110(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201d110 operator*(fx32 s) const
    {
        return Vec_0201d110(FxMul_0201d110(x, s), FxMul_0201d110(y, s), FxMul_0201d110(z, s));
    }
    Vec_0201d110 &operator+=(const Vec_0201d110 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Vec_0201d110 &operator-=(const Vec_0201d110 &o)
    {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
};

typedef struct {
    Vec_0201d110 r[3];
} Mtx_0201d110_Projectile_Launch;

struct Key_0201d110 {
    s32 v;
    Key_0201d110() {}
    bool operator==(const Key_0201d110 &o) const { return v == o.v; }
};

struct Owner_0201d110 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    Key_0201d110 GetKey() { Key_0201d110 r; ((void (*)(Key_0201d110 *, void *))(*(void ***)this)[4])(&r, this); return r; }
    Vec_0201d110 f4;
    Mtx_0201d110_Projectile_Launch f10;
    u8 pad34[0xd8 - 0x34];
    Mtx_0201d110_Projectile_Launch fd8;
    u8 padfc[0x76c - 0xfc];
    Sub_0201d110 *f76c;
    u8 pad770[0x83c - 0x770];
    s32 f83c;
    u8 pad840[0x85a - 0x840];
    u8 f85a;
    u8 pad85b[0xa60 - 0x85b];
    Vec_0201d110 fa60;
};

struct Fx_0201d110_Projectile_Launch {
    u8 pad0[4];
    Vec_0201d110 f4;
    Mtx_0201d110_Projectile_Launch f10;
    u8 pad34[0x50 - 0x34];
    Owner_0201d110 *f50;
    s32 f54;
    u8 pad58[0x6c - 0x58];
    Trail *f6c;
    u8 pad70[0x90 - 0x70];
    s32 f90;
    u8 pad94[0x98 - 0x94];
    s32 f98;
    u8 pad9c[0xa0 - 0x9c];
    s32 fa0;
    s32 fa4;
    s32 fa8;
    u8 padac[0xbc - 0xac];
    Vec_0201d110 fbc;
    u8 fc8;
    u8 padc9[0xd4 - 0xc9];
    s32 fd4;
    u8 pad_d8[0xdc - 0xd8];
    u8 fdc;
    u8 fdd;
    u8 fde;
};

typedef struct {
    u8 pad[0x54];
    fx32 f54;
    fx32 f58;
    fx32 f5c;
    fx32 f60;
    fx32 f64;
    fx32 f68;
    fx32 f6c;
    fx32 f70;
    fx32 f74;
    u8 pad78[0x7c - 0x78];
    Key_0201d110 f7c;
} Data_0201d110_Projectile_Launch;

#pragma thumb on

static inline ProjectileType *Find_0201d110(s32 type)
{
    int i;
    for (i = 0; i < 0x15; i++) {
        if (type == sProjectileTypes[(u32)i].kind)
            return &sProjectileTypes[i];
    }
    return 0;
}

static inline void Scale_0201d110(s32 *out, const Vec_0201d110 *v, fx32 s)
{
    fx32 z = FxMul_0201d110(v->z, s);
    fx32 y = FxMul_0201d110(v->y, s);
    fx32 x = FxMul_0201d110(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void VAdd_0201d110(Vec_0201d110 *a, const Vec_0201d110 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void VSub_0201d110(Vec_0201d110 *a, const Vec_0201d110 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

void Projectile_Launch(Fx_0201d110_Projectile_Launch *o, Owner_0201d110 *owner, s32 type, s32 angle, s32 a4, u8 a5, u8 a6, const Vec_0201d110 *a7)
{
    Mtx_0201d110_Projectile_Launch m;
    Vec_0201d110 fwd;
    Vec_0201d110 up;
    Vec_0201d110 side;
    Vec_0201d110 pos;
    Mtx_0201d110_Projectile_Launch id;
    Mtx_0201d110_Projectile_Launch r;
    Mtx_0201d110_Projectile_Launch t;
    Mtx_0201d110_Projectile_Launch r2;
    Vec_0201d110 d1;
    Vec_0201d110 d2;
    Vec_0201d110 d3;
    Vec_0201d110 d4;
    Vec_0201d110 d5;
    Vec_0201d110 d6;
    Vec_0201d110 d7;
    Vec_0201d110 d8;
    Vec_0201d110 d9;
    ProjectileType *e;
    u16 color;

    e = Find_0201d110(type);
    o->fa0 = type;
    o->f50 = owner;
    o->f54 = a4;
    o->fc8 = a5;
    o->f98 = e->lifeFrames;
    o->fa4 = e->hitRadius;
    o->fa8 = e->blastRadius;
    o->f90 = e->motion;
    o->fd4 = e->animDelay;
    angle = (u16)angle;
    o->fdc = (angle > 0x4000 && angle < 0xc000) ? 1 : 0;
    if (o->fdc && o->f90 != 2)
        o->f98 /= 2;

    color = 0x3def;
    if (o->f50->GetKey() == (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f7c) {
        Owner_0201d110 *k = o->f50;
        if (type == 2 || type == 6 || type == 8 || type == 0xc || type == 0xe) {
            o->fdd = 1;
            o->fde = 0;
        } else {
            o->fdd = 0;
        }
        m = k->fd8;
        if (k->f85a) {
            {
                const Vec_0201d110 *pv = &k->fa60;
                fwd = *pv;
            }
            VEC_Normalize((const VecFx32 *)&fwd, (VecFx32 *)&fwd);
            up = m.r[1];
            VEC_CrossProduct((const VecFx32 *)&fwd, (const VecFx32 *)&up, (VecFx32 *)&side);
            m.r[0] = side;
            m.r[2] = fwd;
        }
        switch (k->f83c) {
        case 14: color = 0x3e0; break;
        case 10: color = 0x3c1f; break;
        case 9: color = 0x7c0f; break;
        case 8: color = 0x1f; break;
        case 2: color = 0x1ff; break;
        case 6: color = 0; break;
        case 0: color = 0x7c00; break;
        case 1: color = 0x3ff; break;
        case 4: color = 0x1f; break;
        case 19: color = 0x3e0; break;
        case 13: color = 0x7fff; break;
        case 3: color = 0x3def; break;
        case 18: color = 0x3ff; break;
        case 15: color = 0x3ff; break;
        case 16: color = 0x3e0; break;
        case 7: color = 0x1f; break;
        case 11: color = 0x3ff; break;
        case 5: color = 0x3ff; break;
        case 12: color = 0x7fff; break;
        case 17: color = 0x1f; break;
        }
    } else {
        m = o->f50->f10;
    }
    o->f6c->colour = color;

    {
        const Vec_0201d110 *src = a7;
        if (src == 0)
            src = &o->f50->f4;
        *(Vec_0201d110 *)&pos = *src;
    }
    if (o->f90 == 0) {
        o->f4 = pos;
        MTX_Identity33_(&id);
        o->f10 = id;
    } else {
        if (o->f90 == 1) {
            Scale_0201d110((s32 *)&d1, &m.r[2], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f74);
            pos.x -= d1.x;
            pos.y -= d1.y;
            pos.z -= d1.z;
        } else {
            Scale_0201d110((s32 *)&d2, &m.r[1], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f70);
            pos.x += d2.x;
            pos.y += d2.y;
            pos.z += d2.z;
            if (o->fdc) {
                Scale_0201d110((s32 *)&d3, &m.r[2], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f6c);
                pos.x -= d3.x;
                pos.y -= d3.y;
                pos.z -= d3.z;
            } else {
                Scale_0201d110((s32 *)&d4, &m.r[2], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f68);
                pos.x += d4.x;
                pos.y += d4.y;
                pos.z += d4.z;
            }
        }
        if (o->fa0 == 0x1f) {
            Scale_0201d110((s32 *)&d5, &m.r[2], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f64);
            pos.x += d5.x;
            pos.y += d5.y;
            pos.z += d5.z;
        }
        if (o->fa0 == 0x19) {
            Sub_0201d110 *q;
            Scale_0201d110((s32 *)&d6, &m.r[1], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f60);
            pos.x += d6.x;
            pos.y += d6.y;
            pos.z += d6.z;
            Scale_0201d110((s32 *)&d7, &m.r[2], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f5c);
            pos.x += d7.x;
            pos.y += d7.y;
            pos.z += d7.z;
            q = o->f50->f76c;
            if (q) {
                if (q->f94 == 3) {
                    Scale_0201d110((s32 *)&d8, &m.r[0], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f58);
                    pos.x += d8.x;
                    pos.y += d8.y;
                    pos.z += d8.z;
                } else {
                    Scale_0201d110((s32 *)&d9, &m.r[0], (*(Data_0201d110_Projectile_Launch *)&sProjectileTuning).f54);
                    pos.x += d9.x;
                    pos.y += d9.y;
                    pos.z += d9.z;
                }
            }
        }
        o->f4 = pos;
        o->f10 = m;
    }

    if (o->f90 == 2) {
        s32 a;
        MTX_RotY33_((fx32 *)&r, FX_SinCosTable_[(angle >> 4) << 1], FX_SinCosTable_[(u32)(((angle >> 4) << 1) + 1)]);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&r, (const Mtx33_01ffeb98 *)&m, (Mtx33_01ffeb98 *)&t);
        a = 0xf000;
        if (o->fa0 == 0x1f)
            a = 0xf400;
        MTX_RotX33_((u8 *)&r, FX_SinCosTable_[(a >> 4) << 1], FX_SinCosTable_[(u32)(((a >> 4) << 1) + 1)]);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&r, (const Mtx33_01ffeb98 *)&t, (Mtx33_01ffeb98 *)&r);
        o->f10 = r;
    } else if (angle != 0) {
        MTX_RotY33_((fx32 *)&r2, FX_SinCosTable_[(angle >> 4) << 1], FX_SinCosTable_[(u32)(((angle >> 4) << 1) + 1)]);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&r2, (const Mtx33_01ffeb98 *)&m, (Mtx33_01ffeb98 *)&r2);
        o->f10 = r2;
    }
    {
        Mtx_0201d110_Projectile_Launch *mp = &o->f10;
        Vec_0201d110 *row = &mp->r[2];
        o->fbc = *row;
    }
    Projectile_InitMotion((UnkStruct_0201cf58_Projectile_InitMotion *)o);
}

#pragma thumb reset

static inline fx32 FxMul_0201d894(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201d894 {
    fx32 x, y, z;
    Vec_0201d894() {}
    Vec_0201d894(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201d894 operator*(fx32 s) const
    {
        return Vec_0201d894(FxMul_0201d894(x, s), FxMul_0201d894(y, s), FxMul_0201d894(z, s));
    }
};

typedef struct {
    Vec_0201d894 r[3];
} Mtx_0201d894_Projectile_Update;

typedef struct {
    u8 pad0[4];
    Vec_0201d894 f4;
    Mtx_0201d894_Projectile_Update f10;
    u8 pad34[0x938 - 0x34];
    s32 f938;
} Obj50_0201d894_Projectile_Update;

struct Fx_0201d894 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void Start(s32 a);
    Vec_0201d894 f4;
    Mtx_0201d894_Projectile_Update f10;
    Vec_0201d894 f34;
    void *f40;
    u8 pad44[0x50 - 0x44];
    Obj50_0201d894_Projectile_Update *f50;
    u8 pad54[0x58 - 0x54];
    Obj58_0201d894 *f58;
    fx32 f5c;
    u8 pad60[0x84 - 0x60];
    fx32 f84;
    fx32 f88;
    fx32 f8c;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9c;
    s32 fa0;
    u8 pada4[0xb0 - 0xa4];
    Vec_0201d894 fb0;
    Vec_0201d894 fbc;
    u8 padc8[0xd0 - 0xc8];
    s32 fd0;
    s32 fd4;
};

#pragma thumb on

static inline void Scale_0201d894(s32 *out, const Vec_0201d894 *v, fx32 s)
{
    fx32 z = FxMul_0201d894(v->z, s);
    fx32 y = FxMul_0201d894(v->y, s);
    fx32 x = FxMul_0201d894(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201d894(s32 *out, const Vec_0201d894 *a, const Vec_0201d894 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Set_0201d894(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void Projectile_Update(Fx_0201d894 *o)
{
    Vec_0201d894 prev;
    Vec_0201d894 c0a;
    Vec_0201d894 c0b;
    Vec_0201d894 c5a;
    Vec_0201d894 c5b;
    Vec_0201d894 v;
    Vec_0201d894 s;
    Vec_0201d894 d2;
    RayHit hit;
    Vec_0201d894 d1;
    Vec_0201d894 dir;
    Vec_0201d894 n;
    fx32 len;
    prev = o->f4;
    switch (o->f90) {
    case 1:
        Projectile_UpdateDropped((UnkStruct_0201e234_Projectile_UpdateDropped *)o);
        break;
    case 2:
        Scale_0201d894((s32 *)&d1, &o->fbc, o->f84);
        v = d1;
        o->f88 += o->f8c;
        Scale_0201d894((s32 *)&d2, &o->fb0, -o->f88);
        v.x += d2.x;
        v.y += d2.y;
        v.z += d2.z;
        Set_0201d894((s32 *)&s, v.x, v.y, v.z);
        len = VEC_Mag((const VecFx32 *)&v);
        n = s;
        VEC_Normalize((const VecFx32 *)&n, (VecFx32 *)&n);
        dir = n;
        if (Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&o->f4, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, len) && hit.dist <= len) {
            Projectile_Explode((Projectile *)o, 1);
            o->Start(0);
        }
        o->f4.x += v.x;
        o->f4.y += v.y;
        o->f4.z += v.z;
        break;
    case 3:
        Projectile_UpdateBullet((W121Fx *)o);
        break;
    case 4:
        Projectile_UpdateHoming((W121Fx *)o);
        break;
    case 5: {
        Vec_0201d894 d;
        o->f4 = o->f50->f4;
        o->f10 = o->f50->f10;
        o->f94 = 0x63;
        if (o->fa0 == 4) {
            Mtx_0201d894_Projectile_Update *mp = &o->f10;
            Vec_0201d894 *row = &mp->r[1];
            Scale_0201d894((s32 *)&c5a, row, (*(Data_0201d894 *)&sProjectileTuning).f28);
            d = c5a;
        } else {
            Mtx_0201d894_Projectile_Update *mp = &o->f10;
            Vec_0201d894 *row = &mp->r[1];
            Scale_0201d894((s32 *)&c5b, row, (*(Data_0201d894 *)&sProjectileTuning).f24);
            d = c5b;
        }
        o->f4.x += d.x;
        o->f4.y += d.y;
        o->f4.z += d.z;
        if (o->f98 == 10) {
            Projectile_Explode((Projectile *)o, 0);
        }
        break;
    }
    case 0: {
        Vec_0201d894 *q = &o->f34;
        Vec_0201d894 t = *q;
        if (o->f98 > 15) {
            Set_0201d894((s32 *)&c0a, FxMul_0201d894(t.x, (*(Data_0201d894 *)&sProjectileTuning).f20), FxMul_0201d894(t.y, (*(Data_0201d894 *)&sProjectileTuning).f20), FxMul_0201d894(t.z, (*(Data_0201d894 *)&sProjectileTuning).f20));
            o->f34 = c0a;
        } else {
            Set_0201d894((s32 *)&c0b, FxMul_0201d894(t.x, (*(Data_0201d894 *)&sProjectileTuning).f1c), FxMul_0201d894(t.y, (*(Data_0201d894 *)&sProjectileTuning).f1c), FxMul_0201d894(t.z, (*(Data_0201d894 *)&sProjectileTuning).f1c));
            o->f34 = c0b;
        }
        break;
    }
    }
    if (o->f94 > 0) {
        o->f94--;
    }
    if (o->f98 > 0) {
        o->f98--;
        Projectile_CheckHits((Fx_0201f070 *)o, (s32)&prev);
    } else {
        if (o->fa0 == 9 && o->f50->f938 == 0x13) {
            Racer_SetPickup((Racer *)o->f50, 0, 1);
        }
        o->Start(0);
    }
    if (o->fd4 > 0) {
        o->fd4--;
    } else if (o->fd0 >= 0) {
        s32 m;
        s32 t = *(volatile s32 *)&o->fd0 + 0x1000;
        o->fd0 = t;
        m = o->f58->fc->f4 << 12;
        if (t > m) {
            t = m;
        }
        o->fd0 = t;
        o->f5c = t;
    }
    Model_UpdateAnims((Model *)o->f40);
}
#pragma thumb reset

