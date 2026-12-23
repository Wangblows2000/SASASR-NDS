// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Items/Projectile.h"
#include "engine/Core/NameHash.h"
#include "engine/Math/Math.h"
#include "engine/Math/Vector.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Resource/AssetCache.h"
#include "game/AI/AiController.h"
#include "game/Audio/AudioManager.h"
#include "game/Entities/EntityManager.h"
#include "game/Entities/Trap.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Data_0201e234 Data_0201e234;
typedef struct Data_0201ed20 Data_0201ed20;
typedef struct Ent_0201e234 Ent_0201e234;
typedef struct Fx_0201d110_Projectile_Launch Fx_0201d110_Projectile_Launch;
typedef struct Mtx_0201e234 Mtx_0201e234;
typedef struct Owner_0201d110 Owner_0201d110;
typedef struct SVec_0201e234 SVec_0201e234;
typedef struct SVec_0201e53c SVec_0201e53c;
typedef struct UnkArg_020362ec_Trap_OnProjectileHit UnkArg_020362ec_Trap_OnProjectileHit;
typedef struct UnkG70_0201ec14 UnkG70_0201ec14;
typedef struct UnkList_0201ec14 UnkList_0201ec14;
typedef struct UnkNode_0201ec14 UnkNode_0201ec14;
typedef struct UnkObj_0201cccc_Projectile_InitModel UnkObj_0201cccc_Projectile_InitModel;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;

struct Data_0201ed20 {
    u8 pad[0x18];
    s32 f18;
    u8 pad1c[0x38 - 0x1c];
    s32 f38;
};

struct SVec_0201e234 { s16 v[3]; };

struct Mtx_0201e234 {
    fx32 m[3][3];
};

struct Ent_0201e234 {
    u8 pad0[0xc];
    SVec_0201e234 p0;
    SVec_0201e234 p1;
    u8 pad18[0x20 - 0x18];
};

struct Data_0201e234 {
    u8 pad[0x3c];
    fx32 f3c;
    fx32 f40;
    fx32 f44;
};

struct SVec_0201e53c {
    s16 v[3];
};

struct UnkNode_0201ec14 {
    UnkVec_0201ec14 pos;
    u8 padc[0x20 - 0xc];
};

struct UnkList_0201ec14 {
    UnkNode_0201ec14 *nodes;
};

struct UnkG70_0201ec14 {
    u8 pad0[0x2658];
    UnkList_0201ec14 *list;
};

static inline fx32 FxMul_0201e234(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201e234 {
    fx32 x, y, z;
    Vec_0201e234() {}
    Vec_0201e234(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201e234(const SVec_0201e234 &s) : x(s.v[0]), y(s.v[1]), z(s.v[2]) {}
    Vec_0201e234 operator*(fx32 s) const
    {
        return Vec_0201e234(FxMul_0201e234(x, s), FxMul_0201e234(y, s), FxMul_0201e234(z, s));
    }
    Vec_0201e234 operator+(const Vec_0201e234 &o) const
    {
        return Vec_0201e234(x + o.x, y + o.y, z + o.z);
    }
    Vec_0201e234 &operator+=(const Vec_0201e234 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

typedef struct {
    u8 pad0[4];
    Vec_0201e234 f4;
    u8 pad10[0xd8 - 0x10];
    Mtx_0201e234 fd8;
} Obj50_0201e234_Projectile_UpdateDropped;

struct UnkStruct_0201e234_Projectile_UpdateDropped {
    u8 pad0[4];
    Vec_0201e234 f4;
    Mtx_0201e234 f10;
    Vec_0201e234 f34;
    u8 pad40[0x50 - 0x40];
    Obj50_0201e234_Projectile_UpdateDropped *f50;
    u8 pad54[0x84 - 0x54];
    fx32 f84;
    u8 pad88[0x94 - 0x88];
    s32 f94;
    s32 f98;
    s32 f9c;
    s32 fa0;
    u8 pada4[0xbc - 0xa4];
    Vec_0201e234 fbc;
    u8 padc8[0xd8 - 0xc8];
    s32 fd8;
};

#pragma thumb on

static inline void Scale_0201e234(s32 *out, const Vec_0201e234 *v, fx32 s)
{
    fx32 z = FxMul_0201e234(v->z, s);
    fx32 y = FxMul_0201e234(v->y, s);
    fx32 x = FxMul_0201e234(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201e234(s32 *out, const Vec_0201e234 *a, const Vec_0201e234 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void MakeMtx_0201e234(s32 *out, const Vec_0201e234 *a, const Vec_0201e234 *b, const Vec_0201e234 *c)
{
    out[0] = a->x;
    out[1] = a->y;
    out[2] = a->z;
    out[3] = b->x;
    out[4] = b->y;
    out[5] = b->z;
    out[6] = c->x;
    out[7] = c->y;
    out[8] = c->z;
}

static inline void Load_0201e234(s32 *out, const SVec_0201e234 *s)
{
    out[0] = s->v[0];
    out[1] = s->v[1];
    out[2] = s->v[2];
}

static inline Ent_0201e234 *GetEnt_0201e234(s32 idx)
{
    return &(**(Ent_0201e234 ***)(gTrack + 0x2658))[idx];
}

void Projectile_UpdateDropped(UnkStruct_0201e234_Projectile_UpdateDropped *o)
{
    if (o->fd8 > 0) {
        o->fd8--;
        o->f94 = 0x78;
        if (o->fa0 == 15) {
            Vec_0201e234 c;
            Vec_0201e234 a;
            Vec_0201e234 b;
            Mtx_0201e234 m;
            Vec_0201e234 n;
            Vec_0201e234 d;
            Scale_0201e234((s32 *)&d, &o->fbc, (*(Data_0201e234 *)&sProjectileTuning).f44);
            Add_0201e234((s32 *)&n, &o->f50->f4, &d);
            o->f4 = n;
            {
                u8 *t = (u8 *)gTrack;
                Load_0201e234((s32 *)&a, &(**(Ent_0201e234 ***)(t + 0x2658))[o->f9c].p0);
                Load_0201e234((s32 *)&b, &(**(Ent_0201e234 ***)(t + 0x2658))[o->f9c].p1);
            }
            VEC_CrossProduct((const VecFx32 *)&b, (const VecFx32 *)&a, (VecFx32 *)&c);
            MakeMtx_0201e234((s32 *)&m, &b, &a, &c);
            o->f10 = m;
        } else {
            Vec_0201e234 n;
            Vec_0201e234 d;
            Scale_0201e234((s32 *)&d, &o->fbc, (*(Data_0201e234 *)&sProjectileTuning).f40);
            Add_0201e234((s32 *)&n, &o->f50->f4, &d);
            o->f4 = n;
            o->f10 = o->f50->fd8;
        }
    } else {
        Vec_0201e234 d;
        Scale_0201e234((s32 *)&d, &o->fbc, o->f84);
        o->f4.x += d.x;
        o->f4.y += d.y;
        o->f4.z += d.z;
        o->f84 = FX_Mul(o->f84, 0xe66);
    }
    if (o->f98 <= 15) {
        Vec_0201e234 d;
        Vec_0201e234 *q = &o->f34;
        Scale_0201e234((s32 *)&d, q, (*(Data_0201e234 *)&sProjectileTuning).f3c);
        o->f34 = d;
    }
}
#pragma thumb reset

/* Item/projectile effect object (0x0201d894 family). C++ only (virtual Start). */

struct W121Key {
    s32 v;
    W121Key() {}
    bool operator==(const W121Key &o) const { return v == o.v; }
};

static inline fx32 W121_FxMul(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct W121Item {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    W121Key GetKey() { W121Key r; ((void (*)(W121Key *, void *))(*(void ***)this)[4])(&r, this); return r; }
    VecFx32 f4;
    W121Mtx f10;
    u8 pad34[0xd8 - 0x34];
    W121Mtx fd8;
};

struct W121Fx {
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
    VecFx32 f4;
    W121Mtx f10;
    VecFx32 f34;
    void *f40;
    u8 pad44[0x49 - 0x44];
    u8 f49;
    u8 pad4a[0x50 - 0x4a];
    W121Obj50 *f50;
    struct W121Item *f54;
    W121Obj58 *f58;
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
    u8 pada4[0xa8 - 0xa4];
    s32 fa8;
    s32 fac;
    VecFx32 fb0;
    VecFx32 fbc;
    s32 fc8;
    s32 fcc;
    s32 fd0;
    s32 fd4;
    s32 fd8;
    u8 fdc;
};

typedef struct {
    u8 pad[0x1c];
    fx32 f1c;
    fx32 f20;
    fx32 f24;
    fx32 f28;
    fx32 f2c;
    fx32 f30;
    fx32 f34;
    u8 pad38[0x48 - 0x38];
    fx32 f48;
    fx32 f4c;
    fx32 f50;
    u8 pad54[0x78 - 0x54];
    fx32 f78;
    W121Key f7c;
} W121Data_Projectile_UpdateHoming;

/* Cast-pointer helpers: keep Vec temporaries on the stack. */
static inline void W121_Scale(s32 *out, const VecFx32 *v, fx32 s)
{
    fx32 z = W121_FxMul(v->z, s);
    fx32 y = W121_FxMul(v->y, s);
    fx32 x = W121_FxMul(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Add(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Sub(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Neg(s32 *out, const VecFx32 *a)
{
    fx32 z = -a->z;
    fx32 y = -a->y;
    fx32 x = -a->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Set(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void W121_Spawn(void *owner, s32 type)
{
    W121Fx *fx;
    s32 i;
    W121Fx **tab = (W121Fx **)data_027e0068;
    for (i = 0; i < 12; i++) {
        fx = tab[i];
        if (!fx->f49) {
            Projectile_Launch((Fx_0201d110_Projectile_Launch *)fx, (Owner_0201d110 *)owner, type, 0, 0, 0, *((u8 *)owner + 0xc58), 0);
            Projectile_InitModel((UnkObj_0201cccc_Projectile_InitModel *)fx);
            fx->Start(1);
            break;
        }
    }
}

#define ABS_0201e53c(x) ((x) < 0 ? -(x) : (x))
#define MAX_0201e53c(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on

static inline void Load_0201e53c(s32 *out, const SVec_0201e53c *s)
{
    out[0] = s->v[0];
    out[1] = s->v[1];
    out[2] = s->v[2];
}

static inline void ScaleS_0201e53c(s32 *out, const SVec_0201e53c *v, fx32 s)
{
    fx32 z = W121_FxMul(v->v[2], s);
    fx32 y = W121_FxMul(v->v[1], s);
    fx32 x = W121_FxMul(v->v[0], s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline PathNode *GetEnt_0201e53c(s32 idx)
{
    return &(**(PathNode ***)((*(u8 * *)&gTrack) + 0x2658))[idx];
}

void Projectile_UpdateHoming(W121Fx *o)
{
    VecFx32 dir;
    VecFx32 to;
    VecFx32 v;
    VecFx32 a;
    VecFx32 c;
    W121Mtx m;
    VecFx32 pos;
    VecFx32 sc;
    VecFx32 sd;
    VecFx32 diff;
    VecFx32 sv1;
    VecFx32 q;
    VecFx32 q2;
    VecFx32 p;
    VecFx32 ws;
    VecFx32 w;
    VecFx32 e;
    s32 idx;
    s32 dx, dy, dz;
    void *self;
    VecFx32 acc;
    BOOL hit;
    SVec_0201e53c *s1;
    SVec_0201e53c *s2;
    s32 n;
    fx32 y;
    fx32 z;
    fx32 x;
    s32 i;
    s32 cnt;

    {
        W121Mtx *mp = &o->f10;
        VecFx32 *row = &mp->r[2];
        dir = *row;
    }
    if (o->f54 != NULL && o->f54->GetKey() == (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f7c) {
        ((void (*)(W121Item *))Racer_unk_0202b8a8)(o->f54);
    }
    if (o->f54 != NULL && (dx = o->f4.x - o->f54->f4.x, dx = ABS_0201e53c(dx),
                           dy = o->f4.y - o->f54->f4.y, dy = ABS_0201e53c(dy),
                           dz = o->f4.z - o->f54->f4.z, dz = ABS_0201e53c(dz),
                           MAX_0201e53c(dx, MAX_0201e53c(dy, dz)) < 0x12c000)) {
        W121Mtx *mp;
        if (o->f54->GetKey() == (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f7c) {
            mp = &o->f54->fd8;
        } else {
            mp = &o->f54->f10;
        }
        {
            VecFx32 *row = &mp->r[1];
            W121_Scale((s32 *)&sc, row, (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f78);
        }
        W121_Add((s32 *)&pos, &o->f54->f4, &sc);
        W121_Sub((s32 *)&to, &pos, &o->f4);
        VEC_Normalize(&to, &to);
        W121_Sub((s32 *)&diff, &to, &dir);
        W121_Scale((s32 *)&sd, &diff, (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f34);
        dir.x += sd.x;
        dir.y += sd.y;
        dir.z += sd.z;
        VEC_Normalize(&dir, &dir);
    } else {
        Projectile_UpdatePathNode((UnkStruct_0201ec14 *)o);
        if (o->fdc) {
            idx = Track_GetPrevPathNode((Track *)(*(u8 * *)&gTrack), Track_GetPrevPathNode((Track *)(*(u8 * *)&gTrack), o->f9c));
        } else {
            idx = Track_GetNextPathNode((Track *)(*(u8 * *)&gTrack), Track_GetNextPathNode((Track *)(*(u8 * *)&gTrack), o->f9c));
        }
        {
            SVec_0201e53c *svp = &(*(SVec_0201e53c *)&GetEnt_0201e53c(idx)->up);
            ((s32 *)&sv1)[0] = x = svp->v[0];
            ((s32 *)&sv1)[1] = y = svp->v[1];
            ((s32 *)&sv1)[2] = z = svp->v[2];
            acc.x = W121_FxMul(x, (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f30);
            acc.y = W121_FxMul(y, (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f30);
            acc.z = W121_FxMul(z, (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f30);
        }
        if (o->fac != 0) {
            fx32 r;
            r = FX_Mul(FX_SinCosTable_[((u16)(o->f98 * o->fac) >> 4) * 2 + 1], 0x3c000);
            {
                PathNode *ep = GetEnt_0201e53c(idx);
                s1 = &(*(SVec_0201e53c *)&ep->up);
                ScaleS_0201e53c((s32 *)&q, s1, r);
            }
            acc.x += q.x;
            acc.y += q.y;
            acc.z += q.z;
            r = FX_Mul(FX_SinCosTable_[((u16)(o->f98 * o->fac) >> 4) * 2], 0x3c000);
            {
                PathNode *ep = GetEnt_0201e53c(idx);
                s2 = &(*(SVec_0201e53c *)&ep->side);
                ScaleS_0201e53c((s32 *)&q2, s2, r);
            }
            acc.x += q2.x;
            acc.y += q2.y;
            acc.z += q2.z;
        }
        W121_Add((s32 *)&p, &GetEnt_0201e53c(idx)->pos, &acc);
        W121_Sub((s32 *)&v, &p, &o->f4);
        VEC_Normalize(&v, &v);
        W121_Sub((s32 *)&w, &v, &dir);
        W121_Scale((s32 *)&ws, &w, 0x133);
        dir.x += ws.x;
        dir.y += ws.y;
        dir.z += ws.z;
        VEC_Normalize(&dir, &dir);
        if (o->fa0 == 9 && o->f98 < 0x348 && *(s32 *)((u8 *)(self = o->f50) + 0x834) == 1) {
            cnt = 0;
            hit = FALSE;
            n = *(s32 *)((*(u8 * *)&gRace) + 0x774);
            for (i = 0; i < n; i++) {
                Racer *r = gRacers[i];
                s32 dx, dy, dz, d;
                if ((void *)r == self) {
                    continue;
                }
                if (!r->isTargetable) {
                    continue;
                }
                dx = o->f4.x - r->base.pos.x;
                dx = ABS_0201e53c(dx);
                dy = o->f4.y - r->base.pos.y;
                dy = ABS_0201e53c(dy);
                dz = o->f4.z - r->base.pos.z;
                dz = ABS_0201e53c(dz);
                d = MAX_0201e53c(dx, MAX_0201e53c(dy, dz));
                if (o->fa8 <= d) {
                    continue;
                }
                cnt++;
                if (r->racePosition == 1) {
                    hit = TRUE;
                }
            }
            if (hit || cnt >= 3) {
                Projectile_Explode((Projectile *)o, 1);
                o->f98 = 0;
            }
        }
    }
    W121_Scale((s32 *)&e, &dir, o->f84);
    o->f4.x += e.x;
    o->f4.y += e.y;
    o->f4.z += e.z;
    if (o->f84 < (*(W121Data_Projectile_UpdateHoming *)&sProjectileTuning).f2c) {
        o->f84 += 0x800;
    }
    {
        W121Mtx *mp = &o->f10;
        VecFx32 *row = &mp->r[1];
        c = *row;
    }
    o->f10.r[2] = dir;
    VEC_CrossProduct(&c, &dir, &a);
    o->f10.r[0] = a;
    VEC_CrossProduct(&dir, &a, &c);
    o->f10.r[1] = c;
    if (o->fa0 == 10) {
        MTX_RotZ33_((fx32 *)&m, data_020fe638[0], data_020fe638[1]);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&m, (const Mtx33_01ffeb98 *)&o->f10, (Mtx33_01ffeb98 *)&o->f10);
    }
}

static inline void VSub_0201ec14(const UnkVec_0201ec14 *a, const UnkVec_0201ec14 *b, s32 *r) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    r[0] = x;
    r[1] = y;
    r[2] = z;
}
#define VSUB_0201ec14(d, a, b) do { UnkVec_0201ec14 t_; VSub_0201ec14(a, b, (s32 *)&t_); (d).x = t_.x; (d).y = t_.y; (d).z = t_.z; } while (0)

void Projectile_UpdatePathNode(UnkStruct_0201ec14 *p) {
    UnkVec_0201ec14 a;
    UnkVec_0201ec14 b;
    s32 cur = p->f9c;
    s32 next = Track_GetNextPathNode((Track *)(*(UnkG70_0201ec14 * *)&gTrack), cur);
    s32 prev;

    VSUB_0201ec14(a, &p->pos, &(*(UnkG70_0201ec14 * *)&gTrack)->list->nodes[cur].pos);
    VSUB_0201ec14(b, &(*(UnkG70_0201ec14 * *)&gTrack)->list->nodes[next].pos, &(*(UnkG70_0201ec14 * *)&gTrack)->list->nodes[cur].pos);
    if (VEC_DotProduct((const VecFx32 *)&a, (const VecFx32 *)&b) > 0) {
        p->f9c = next;
        return;
    }
    prev = Track_GetPrevPathNode((Track *)(*(UnkG70_0201ec14 * *)&gTrack), cur);
    VSUB_0201ec14(a, &p->pos, &(*(UnkG70_0201ec14 * *)&gTrack)->list->nodes[prev].pos);
    VSUB_0201ec14(b, &(*(UnkG70_0201ec14 * *)&gTrack)->list->nodes[(u32)cur].pos, &(*(UnkG70_0201ec14 * *)&gTrack)->list->nodes[prev].pos);
    if (VEC_DotProduct((const VecFx32 *)&a, (const VecFx32 *)&b) < 0) {
        p->f9c = prev;
    }
}

#pragma thumb reset

#define ABS_0201ed20(x) ((x) < 0 ? -(x) : (x))
#define MAX_0201ed20(a, b) ((a) >= (b) ? (a) : (b))

struct Fx_0201ed20 {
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
    u8 pad4[0x49 - 4];
    u8 f49;
};

#pragma thumb on

static inline void Spawn_0201ed20(void *owner, s32 type)
{
    Fx_0201ed20 *fx;
    s32 i;
    Fx_0201ed20 **tab = (Fx_0201ed20 **)data_027e0068;
    for (i = 0; i < 12; i++) {
        fx = tab[i];
        if (!fx->f49) {
            Projectile_Launch((Fx_0201d110_Projectile_Launch *)fx, (Owner_0201d110 *)owner, type, 0, 0, 0, *((u8 *)owner + 0xc58), 0);
            Projectile_InitModel((UnkObj_0201cccc_Projectile_InitModel *)fx);
            fx->Start(1);
            break;
        }
    }
}

void Projectile_Explode(Projectile *o, BOOL flag)
{
    s32 j;
    Racer *r;
    s32 dx, dy, dz, d;
    VecFx32 v;

    if (o->blastRadius <= (*(Data_0201ed20 *)&sProjectileTuning).f18) {
        return;
    }
    if (flag) {
        if (o->kind == 9) {
            Spawn_0201ed20(o, 0x24);
        } else {
            Spawn_0201ed20(o, 0x23);
        }
        v = o->base.position;
        ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, 0x52f663f9, &v);
    }
    for (j = 0; j < *(s32 *)((*(u8 * *)&gRace) + 0x774); j++) {
        r = gRacers[j];
        if (r == (Racer *)o->owner) {
            continue;
        }
        if (!r->isTargetable) {
            continue;
        }
        dx = o->base.position.x - r->base.pos.x;
        dx = ABS_0201ed20(dx);
        dy = o->base.position.y - r->base.pos.y;
        dy = ABS_0201ed20(dy);
        dz = o->base.position.z - r->base.pos.z;
        dz = ABS_0201ed20(dz);
        d = MAX_0201ed20(dx, MAX_0201ed20(dy, dz));
        if (o->blastRadius <= d) {
            continue;
        }
        Projectile_HitRacer((UnkStruct_0201eed4_Projectile_HitRacer *)o, (u8 *)r);
        if (o->blastRadius <= (*(Data_0201ed20 *)&sProjectileTuning).f38) {
            continue;
        }
        if (!flag) {
            continue;
        }
        if (!Racer_IsCameraTarget((s32)r)) {
            continue;
        }
        Spawn_0201ed20(r, 0x23);
    }
}
#pragma thumb reset

struct Key_0201eed4 {
    s32 v;
    Key_0201eed4() {}
    bool operator==(const Key_0201eed4 &o) const { return v == o.v; }
};

struct Fx_0201eed4 {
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
    u8 pad4[0x49 - 4];
    u8 f49;
};

struct Owner_0201eed4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    Key_0201eed4 GetKey() { Key_0201eed4 r; ((void (*)(Key_0201eed4 *, void *))(*(void ***)this)[4])(&r, this); return r; }
};

struct Hit_0201eed4 {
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
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual BOOL Check(u8 *r, UnkStruct_0201eed4_Projectile_HitRacer *o);
};

typedef struct {
    u8 pad0[0x60];
    Hit_0201eed4 *f60;
} Ctx_0201eed4_Projectile_HitRacer;

struct UnkStruct_0201eed4_Projectile_HitRacer {
    u8 pad0[4];
    VecFx32 f4;
    u8 pad10[0x50 - 0x10];
    Owner_0201eed4 *f50;
    u8 pad54[0x90 - 0x54];
    s32 f90;
    u8 pad94[0xa0 - 0x94];
    s32 fa0;
    u8 pada4[0xa8 - 0xa4];
    s32 fa8;
    u8 padac[0xdd - 0xac];
    u8 fdd;
    u8 fde;
};

typedef struct {
    u8 pad[0x14];
    s32 f14;
    u8 pad18[0x7c - 0x18];
    Key_0201eed4 f7c;
} Data_0201eed4_Projectile_HitRacer;

#define R32_0201eed4(r, off) (*(s32 *)((r) + (off)))

#pragma thumb on

static inline void Spawn_0201eed4(void *owner, s32 type)
{
    s32 i;
    Fx_0201eed4 **tab = (Fx_0201eed4 **)data_027e0068;
    Fx_0201eed4 *fx;
    for (i = 0; i < 12; i++) {
        fx = tab[i];
        if (!fx->f49) {
            Projectile_Launch((Fx_0201d110_Projectile_Launch *)fx, (Owner_0201d110 *)owner, type, 0, 0, 0, *((u8 *)owner + 0xc58), 0);
            Projectile_InitModel((UnkObj_0201cccc_Projectile_InitModel *)fx);
            fx->Start(1);
            break;
        }
    }
}

void Projectile_HitRacer(UnkStruct_0201eed4_Projectile_HitRacer *o, u8 *r)
{
    VecFx32 v;
    VecFx32 v2;
    s32 n;
    s32 t;

    if ((*(Data_0201eed4_Projectile_HitRacer *)&sProjectileTuning).f14 == o->fa8) {
        Spawn_0201eed4(o, 0x22);
        v = o->f4;
        ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, 0xb5bf0982, &v);
    }
    if (Racer_IsInvulnerable((Racer *)r)) {
        return;
    }
    n = R32_0201eed4(r, 0x94c);
    if (n > 0) {
        if (o->fa0 == 15) {
            return;
        }
        if (n > 16) {
            n = 16;
        }
        R32_0201eed4(r, 0x94c) = n;
        return;
    }
    if (!(*(Ctx_0201eed4_Projectile_HitRacer * *)&gRace)->f60->Check(r, o)) {
        if (o->fdd) {
            Racer_AddTripleShotVictim((s32)o->f50, (s32)r, o->fde);
        }
        t = o->fa0;
        if (t == 10) {
            R32_0201eed4(r, 0x954) = 300;
            v2 = o->f4;
            ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, 0x7bd68322, &v2);
            if (R32_0201eed4(r, 0x834) == 1) {
                Racer_SpinOutLight(r);
            }
        } else if (t == 15) {
            if (R32_0201eed4(r, 0x964) <= 0) {
                R32_0201eed4(r, 0x964) = 300;
                if (R32_0201eed4(r, 0x834) == 1) {
                    Racer_SpinOutLight(r);
                }
            }
        } else if (o->f90 == 4) {
            Racer_FlipOut((UnkStruct_02028a4c *)r);
        } else if (t == 0x17) {
            R32_0201eed4(r, 0x960) = 300;
        } else {
            Racer_SpinOutHeavy(r);
        }
    }
    if (o->f50->GetKey() == (*(Data_0201eed4_Projectile_HitRacer *)&sProjectileTuning).f7c) {
        Racer_CreditProjectileHit((Racer *)o->f50, (Racer *)r, (Projectile *)o);
    }
    Racer_SetHitImmunity((s32)r, 0xb4);
}

s32 GameMode_OnProjectileHit(void) {
    return 0;
}

#pragma thumb reset

#define ABS_0201f070(x) ((x) < 0 ? -(x) : (x))
#define MAX_0201f070(a, b) ((a) >= (b) ? (a) : (b))

struct Key_0201f070 {
    s32 v;
    Key_0201f070() {}
    bool operator==(const Key_0201f070 &o) const { return v == o.v; }
};

struct Fx_0201f070 {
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
    VecFx32 f4;
    u8 pad10[0x49 - 0x10];
    u8 f49;
    u8 pad4a[0x50 - 0x4a];
    void *f50;
    u8 pad54[0x90 - 0x54];
    s32 f90;
    s32 f94;
    u8 pad98[0xa0 - 0x98];
    s32 fa0;
    s32 fa4;
    s32 fa8;
};

struct Item_0201f070 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GetTypeHash();
    Key_0201f070 GetKey() { Key_0201f070 r; ((void (*)(Key_0201f070 *, void *))(*(void ***)this)[4])(&r, this); return r; }
    VecFx32 f4;
    u8 pad10[0xc8 - 0x10];
    s32 fc8;
    u8 padcc[0x151 - 0xcc];
    u8 f151;
};

#pragma thumb on

static inline void Spawn_0201f070(void *owner, s32 type)
{
    s32 i;
    Fx_0201f070 *fx;
    Fx_0201f070 **tab = (Fx_0201f070 **)data_027e0068;
    for (i = 0; i < 12; i++) {
        fx = tab[i];
        if (!fx->f49) {
            Projectile_Launch((Fx_0201d110_Projectile_Launch *)fx, (Owner_0201d110 *)owner, type, 0, 0, 0, *((u8 *)owner + 0xc58), 0);
            Projectile_InitModel((UnkObj_0201cccc_Projectile_InitModel *)fx);
            fx->Start(1);
            break;
        }
    }
}

static inline Key_0201f070 StaticKey_0201f070(void)
{
    if (!((*(u32 *)sTrapTypeHashGuard) & 1)) {
        (*(Key_0201f070 *)sTrapTypeHash).v = NameHash_FromString(&(*(Key_0201f070 *)sTrapTypeHash), (const s8 *)data_02104aa8);
        (*(u32 *)sTrapTypeHashGuard) |= 1;
    }
    return (*(Key_0201f070 *)sTrapTypeHash);
}

void Projectile_CheckHits(Fx_0201f070 *o, s32 a1)
{
    s32 i;
    Racer *r;
    s32 dx, dy, dz, d;
    Item_0201f070 *it;

    if (sProjectileTuning.f10 == o->fa4) {
        return;
    }
    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        r = gRacers[i];
        if (!r->isTargetable) {
            continue;
        }
        if (r == o->f50 && o->f94 != 0) {
            continue;
        }
        dx = o->f4.x - r->base.pos.x;
        dx = ABS_0201f070(dx);
        dy = o->f4.y - r->base.pos.y;
        dy = ABS_0201f070(dy);
        dz = o->f4.z - r->base.pos.z;
        dz = ABS_0201f070(dz);
        d = MAX_0201f070(dx, MAX_0201f070(dy, dz));
        if (o->fa4 <= d) {
            continue;
        }
        if (o->fa8 <= sProjectileTuning.fc) {
            Projectile_HitRacer((UnkStruct_0201eed4_Projectile_HitRacer *)o, (u8 *)r);
        } else {
            Projectile_Explode((Projectile *)o, 1);
        }
        if (o->f90 == 5) {
            continue;
        }
        if (o->fa0 == 15) {
            continue;
        }
        o->Start(0);
        break;
    }
    if (!o->f49) {
        return;
    }
    if (!*((*(u8 * *)&gGameData) + 0xbcb)) {
        return;
    }
    for (i = 0; i < *(s32 *)(data_027e0060 + 0x648); i++) {
        it = ((Item_0201f070 **)(data_027e0060 + 0x248))[i];
        if (!(it->GetKey() == StaticKey_0201f070())) {
            continue;
        }
        if (it->f151) {
            continue;
        }
        if (!Segment_IntersectsSphere(&it->f4, o->fa4, (const VecFx32 *)a1, &o->f4, it->fc8)) {
            continue;
        }
        if (!Trap_OnProjectileHit((Trap *)it, (UnkArg_020362ec_Trap_OnProjectileHit *)o)) {
            continue;
        }
        Spawn_0201f070(o, 0x22);
        o->Start(0);
        return;
    }
}
#pragma thumb reset

extern "C" {
struct UnkClass_Unit1f {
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
    virtual void v14(int);
    u8 pad4[0x45];
    u8 b49;
    u8 pad4a[6];
    s32 f50;
    u8 pad54[0xa0 - 0x54];
    s32 fa0;
};
struct UnkStruct_Mgr1f_ProjectilePool_ctor {
    UnkClass_Unit1f *units[12];
    void *res[0x15];
};
}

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

#pragma thumb on
extern "C" UnkStruct_Mgr1f_ProjectilePool_ctor *ProjectilePool_ctor(UnkStruct_Mgr1f_ProjectilePool_ctor *p) {
    int i;
    int j;
    for (i = 0; i < 12; i++) {
        p->units[i] = ((UnkClass_Unit1f * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4, int))EntityManager_CreateEntity)(data_027e0060, Hash(data_02104ef0), None(), 0);
        p->units[i]->v14(0);
    }
    for (j = 0; j < 0x15; j++) {
        p->res[j] = 0;
        if ((*(UnkStruct_Handle4 *)&sProjectileTypes[j].textureAnim).v != -1) {
            p->res[j] = ((void * (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_Load)(Hash(data_02104e48), (*(UnkStruct_Handle4 *)&sProjectileTypes[j].textureAnim), None(), 1);
        }
    }
    return p;
}

ProjectilePool *ProjectilePool_dtor(ProjectilePool *p) {
    int i;
    for (i = 0; i < 0x15; i++) {
        if (p->textureAnims[i] != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)p->textureAnims[i]);
        }
    }
    return p;
}
#pragma thumb reset

extern "C" {
struct UnkStruct_Mgr1f_ProjectilePool_Fire {
    UnkClass_Unit1f *units[12];
    void *res[0x15];
};
}

#pragma thumb on
extern "C" UnkClass_Unit1f *ProjectilePool_Fire(UnkStruct_Mgr1f_ProjectilePool_Fire *p, UnkStruct_0201f328_a *a, int type, int x, u32 s0, u8 s1, u32 s3) {
    int i;
    UnkClass_Unit1f *u;
    if (type == 0x13) {
        for (i = 0; i < 12; i++) {
            u = p->units[i];
            if (u->b49 && u->fa0 == 9 && u->f50 == (s32)a) {
                Projectile_Explode((Projectile *)u, 1);
                p->units[i]->v14(0);
            }
        }
        return 0;
    }
    for (i = 0; i < 12; i++) {
        u = p->units[i];
        if (!u->b49) {
            ((void (*)(UnkClass_Unit1f *, UnkStruct_0201f328_a *, int, u16, u32, u8, u8, u32))Projectile_Launch)(u, a, type, x, s0, s1, a->bc58, s3);
            Projectile_InitModel((UnkObj_0201cccc_Projectile_InitModel *)u);
            u->v14(1);
            return u;
        }
    }
    return 0;
}
#pragma thumb reset

extern "C" {
}

#pragma thumb on
extern "C" void ProjectilePool_AdvanceProjectile(void *p, UnkClass_Unit1f *u, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (u == 0 || !u->b49) break;
        u->v2();
    }
}

UnkEnt_0201f3f4 *ProjectilePool_GetActive(UnkEnt_0201f3f4 **tab, s32 i)
{
    if (i < 0xc) {
        UnkEnt_0201f3f4 *e = tab[i];
        if (e->f49) {
            return e;
        }
    }
    return (UnkEnt_0201f3f4 *)NULL;
}

void Projectile_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sProjectileTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sProjectileTypeHash, (const s8 *)data_02104ab0);
        *(u32 *)sProjectileTypeHash = t0;
        *(u32 *)sProjectileTypeHashGuard = (*(u32 *)sProjectileTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sProjectileTypeHash;
}

#pragma thumb reset

