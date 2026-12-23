// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Racer/Racer.h"
#include "engine/Audio/STAudio.h"
#include "engine/Input/Rumble.h"
#include "engine/Math/Vector.h"
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Ent_01ffd528 Ent_01ffd528;
typedef struct G64_01ffd528 G64_01ffd528;
typedef struct G94_01ffd528 G94_01ffd528;
typedef struct Link_01ffd528 Link_01ffd528;
typedef struct Mtx_01ffd0b0 Mtx_01ffd0b0;
typedef struct Mtx_01ffd528 Mtx_01ffd528;
typedef struct Rec_01ffd528 Rec_01ffd528;
typedef struct UnkRacer_02028634_Racer_SpinOutFromNormal UnkRacer_02028634_Racer_SpinOutFromNormal;
typedef struct Vec_02028634 Vec_02028634;

struct Mtx_01ffd528 { VecFx32 r[3]; };

struct Link_01ffd528 { s32 from; s32 to; };

struct Rec_01ffd528 {
    u8 pad0[0x118];
    s32 f118;
};

struct G64_01ffd528 {
    u8 pad0[0xacc];
    Rec_01ffd528 rec;
};

struct Ent_01ffd528 {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
};

struct G94_01ffd528 {
    s32 cur;
    u8 pad4[8];
    Ent_01ffd528 *tab;
};

struct Mtx_01ffd0b0 { VecFx32 r[3]; };

static inline fx32 FxMul_01ffd0b0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Scale_01ffd0b0(s32 *o, const VecFx32 *v, fx32 s)
{
    fx32 rz = FxMul_01ffd0b0(v->z, s);
    fx32 ry = FxMul_01ffd0b0(v->y, s);
    fx32 rx = FxMul_01ffd0b0(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void CopyC_01ffd0b0(s32 *o, const s32 *v)
{
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
}

static inline void ScaleCopy_01ffd0b0(VecFx32 *out, const VecFx32 *v, fx32 d)
{
    VecFx32 t;
    CopyC_01ffd0b0((s32 *)&t, (const s32 *)v);
    t.x = FxMul_01ffd0b0(t.x, d);
    t.y = FxMul_01ffd0b0(t.y, d);
    t.z = FxMul_01ffd0b0(t.z, d);
    *out = t;
}

static inline void Sub_01ffd0b0(s32 *o, const VecFx32 *a, const VecFx32 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

struct Mgr_01ffd0b0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Hit(Racer *o);
};

typedef struct {
    u8 pad0[0x48];
    CameraManager *f48;
    u8 pad4c[0x60 - 0x4c];
    Mgr_01ffd0b0 *f60;
    u8 pad64[0x77c - 0x64];
    s32 f77c;
} G_01ffd0b0_Racer_UpdateWallHit;

extern "C" {
void Vehicle_UpdateWallCollision(Racer *o, s32 *a, s32 *b, s32 *c, s32 mode);
}

static inline const CharacterInfo *GetEnt_01ffd0b0(s32 i)
{
    return &kCharacters[i];
}

#pragma thumb on

void Racer_UpdateWallHit(Racer *o)
{
    VecFx32 n;
    VecFx32 v;
    s32 a;
    s32 b;
    s32 c;
    s32 mode;
    fx32 d;

    mode = 0;
    if (o->isDrifting) {
        if (o->turnRate > data_02105d50.f60) {
            mode = 8;
        } else {
            mode = 2;
        }
    }
    c = GetEnt_01ffd0b0(o->character)->bodyLengthRatio;
    b = GetEnt_01ffd0b0(o->character)->bodyRadius;
    a = 0x14000;
    Vehicle_UpdateWallCollision(o, &a, &b, &c, mode);
    if (o->base.wallHitMask != 0 && o->speed > data_02105d50.f5c) {
    o->isScraping = 1;
    o->hasCollided = 1;
    {
        const Mtx_01ffd0b0 *mp = &(*(Mtx_01ffd0b0 *)&o->base.rot);
        VEC_CrossProduct(&o->velocity, &mp->r[1], &n);
    }
    if (n.x == 0 && n.y == 0 && n.z == 0) {
        return;
    }
    VEC_Normalize(&n, &n);
    {
        const VecFx32 *src = &o->base.wallNormal;
        v.x = src->x;
        v.y = src->y;
        v.z = src->z;
    }
    {
        VecFx32 p;
        VecFx32 s;
        const Mtx_01ffd0b0 *mp = &(*(Mtx_01ffd0b0 *)&o->base.bodyRot);
        const VecFx32 *row = &mp->r[1];
        d = VEC_DotProduct(&v, row);
        ScaleCopy_01ffd0b0(&p, row, d);
        Sub_01ffd0b0((s32 *)&s, &v, &p);
        v = s;
    }
    VEC_Normalize(&v, &v);
    d = VEC_DotProduct(&n, &v);
    if (o->speed > 0x9000 && (d < 0 ? -d : d) < 0x8cd && o->spinOutTimer == 0) {
        s32 k = 0x8000;
        Racer_SpinOutFromNormal((UnkRacer_02028634_Racer_SpinOutFromNormal *)o, (const Vec_02028634 *)&v, &k);
        if ((*(G_01ffd0b0_Racer_UpdateWallHit * *)&gRace)->f48->target == (Entity *)o) {
            Rumble_PlayHeavyHit();
        }
    } else {
        if ((*(G_01ffd0b0_Racer_UpdateWallHit * *)&gRace)->f48->target == (Entity *)o) {
            Rumble_PlayLightHit();
        }
        {
            VecFx32 t1;
            VecFx32 t2;
            VecFx32 t3;
            fx32 s = FX_Mul(0x1400, VEC_DotProduct(&v, &o->velocity));
            Scale_01ffd0b0((s32 *)&t1, &v, s);
            o->velocity.x -= t1.x;
            o->velocity.y -= t1.y;
            o->velocity.z -= t1.z;
            Scale_01ffd0b0((s32 *)&t2, &v, data_02105d50.f58);
            o->velocity.x += t2.x;
            o->velocity.y += t2.y;
            o->velocity.z += t2.z;
            {
                const Mtx_01ffd0b0 *mp = &(*(Mtx_01ffd0b0 *)&o->base.bodyRot);
                const VecFx32 *row = &mp->r[1];
                Scale_01ffd0b0((s32 *)&t3, row, data_02105d50.f54);
            }
            o->velocity.x -= t3.x;
            o->velocity.y -= t3.y;
            o->velocity.z -= t3.z;
        }
        o->wallAssistTimer = 0x14;
        o->velocity.x = FxMul_01ffd0b0(o->velocity.x, data_02105d50.f50);
        o->velocity.y = FxMul_01ffd0b0(o->velocity.y, data_02105d50.f50);
        o->velocity.z = FxMul_01ffd0b0(o->velocity.z, data_02105d50.f50);
        if (o->controllerType == 0) {
            STAudio_Play((const char *)0xc8613a90, 0, 0);
        }
        if (o->allStarEnergyCooldown == 0) {
            if ((*(G_01ffd0b0_Racer_UpdateWallHit * *)&gRace)->f77c == 2) {
                o->allStarEnergy += 100;
                if (o->allStarEnergy > 10000) {
                    o->allStarEnergy = 10000;
                }
                if (o->allStarEnergy < 0) {
                    o->allStarEnergy = 0;
                }
            }
            o->allStarEnergyCooldown = 60;
        }
        o->gripRecovery = 0;
    }
    (*(G_01ffd0b0_Racer_UpdateWallHit * *)&gRace)->f60->Hit(o);
    } else {
        o->isScraping = 0;
    }
}

#pragma thumb reset

struct Mgr_01ffd528 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void Lap(Racer *o);
};

#pragma thumb on

static inline void Set_01ffd528(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void Sub_01ffd528(s32 *o, const VecFx32 *a, const VecFx32 *b)
{
    Set_01ffd528(o, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void Copy_01ffd528(VecFx32 *o, const VecFx32 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline fx32 Abs_01ffd528(fx32 a)
{
    return a < 0 ? -a : a;
}

static inline fx32 Width_01ffd528(Track *g, s32 i)
{
    return FX_Mul(g->path->nodes[i].width << 12, 0xa00);
}

static inline void SubTo_01ffd528(VecFx32 *o, const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 t;
    Sub_01ffd528((s32 *)&t, a, b);
    Copy_01ffd528(o, &t);
}

static inline void NormTo_01ffd528(VecFx32 *o, const VecFx32 *a)
{
    VecFx32 t;
    Copy_01ffd528(&t, a);
    VEC_Normalize(&t, &t);
    Copy_01ffd528(o, &t);
}

static inline void CopyS_01ffd528(s32 *o, const s32 *a)
{
    o[0] = a[0];
    o[1] = a[1];
    o[2] = a[2];
}

static inline void NormS_01ffd528(s32 *o, const VecFx32 *a)
{
    VecFx32 t;
    CopyS_01ffd528((s32 *)&t, (const s32 *)a);
    VEC_Normalize(&t, &t);
    CopyS_01ffd528(o, (s32 *)&t);
}

static inline void NormCopy_01ffd528(VecFx32 *o, const VecFx32 *a)
{
    VecFx32 t;
    NormS_01ffd528((s32 *)&t, a);
    Copy_01ffd528(o, &t);
}

static inline void DirTo_01ffd528(VecFx32 *o, const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 t;
    Sub_01ffd528((s32 *)&t, a, b);
    NormTo_01ffd528(o, &t);
}

/* takes a byte offset: it is a named local in the caller, which decides its stack slot.
 * g must stay non-const, or the path pointer is hoisted across calls */
static inline const Link_01ffd528 *LinkAt_01ffd528(Track *g, u32 ofs)
{
    return (const Link_01ffd528 *)((u8 *)g->path->links + ofs);
}

static inline const VecFx32 *Fwd_01ffd528(const Racer *o)
{
    const Mtx_01ffd528 *m = &(*(Mtx_01ffd528 *)&o->base.rot);
    return &m->r[2];
}

/* per-frame course progress: nearest path node, passed/fell back over it, lap flag and lap timer */
void Racer_UpdateTrackProgress(Racer *o)
{
    VecFx32 a;
    VecFx32 b;
    s32 idx;
    s32 flag;
    s32 next;
    Rec_01ffd528 *rec;
    Mgr_01ffd528 *mgr;
    fx32 lim;
    Track *g;

    g = gTrack;
    rec = &(*(G64_01ffd528 * *)&gGameData)->rec;
    mgr = (Mgr_01ffd528 *)gRace->mode;
    flag = 0;
    lim = 0x3e7e67;
    if (o->pathNode != -1) {
        lim = Width_01ffd528(g, o->pathNode);
    }
    if (o->pathNode == -1 || (Abs_01ffd528(o->lateralOffset) > lim && o->base.onGround != 0)) {
        o->pathNode = Track_FindNearestPathNode(g, (Vec_020339e8 *)&o->base.pos);
        lim = Width_01ffd528(g, o->pathNode);
    }
    idx = o->pathNode;
    if (o->controllerType == 1) {
        next = AiController_AdvancePathNode((AiController *)o->controller, idx, 1);
    } else if (g->path->nodes[idx].flags & 8) {
        VecFx32 d;
        fx32 best;
        s32 i;
        VecFx32 base;
        u32 ofs;
        next = Track_GetNextPathNode(g, idx);
        Copy_01ffd528(&base, &g->path->nodes[idx].pos);
        DirTo_01ffd528(&d, &g->path->nodes[next].pos, &base);
        best = VEC_DotProduct(&d, Fwd_01ffd528(o));
        for (i = 0; i < g->path->linkCount; i++) {
            ofs = i * sizeof(Link_01ffd528);
            if (idx == LinkAt_01ffd528(g, ofs)->from) {
                VecFx32 e;
                fx32 k;
                DirTo_01ffd528(&e, &g->path->nodes[LinkAt_01ffd528(g, ofs)->to].pos, &base);
                k = VEC_DotProduct(&e, Fwd_01ffd528(o));
                if (best < k) {
                    next = LinkAt_01ffd528(g, ofs)->to;
                    best = k;
                }
            }
        }
    } else {
        next = Track_GetNextPathNode(g, idx);
    }
    SubTo_01ffd528(&a, &o->base.pos, &g->path->nodes[idx].pos);
    SubTo_01ffd528(&b, &g->path->nodes[next].pos, &g->path->nodes[idx].pos);
    if (VEC_DotProduct(&a, &b) > 0) {
        if (o->pathNode == 0) {
            flag = 1;
        }
        if (rec->f118 != 0 && o->pathNode == rec->f118 && o->lapDirection == 1 && o->isFinished == 0) {
            Racer_FinishRace(o, 1, FALSE);
        }
        o->pathNode = next;
    } else {
        s32 prev = Track_GetPrevPathNode(g, idx);
        SubTo_01ffd528(&a, &o->base.pos, &g->path->nodes[prev].pos);
        /* (int): keeps idx * 32 from being shared with the s32 uses above */
        SubTo_01ffd528(&b, &g->path->nodes[(int)idx].pos, &g->path->nodes[prev].pos);
        if (VEC_DotProduct(&a, &b) < 0) {
            o->pathNode = prev;
            if (prev == 0) {
                flag = -1;
            }
        }
    }
    {
        VecFx32 p0;
        VecFx32 p1;
        VecFx32 rel;
        VecFx32 nrm;
        VecFx32 v;
        s32 cur = o->pathNode;
        s32 prv = Track_GetPrevPathNode(g, cur);
        Copy_01ffd528(&p0, &g->path->nodes[prv].pos);
        Copy_01ffd528(&p1, &g->path->nodes[cur].pos);
        o->pathFraction = Segment_GetParamXZ(&o->base.pos, &p0, &p1);
        SubTo_01ffd528(&o->pathDirection, &p1, &p0);
        if (!(o->pathDirection.x == 0 && o->pathDirection.y == 0 && o->pathDirection.z == 0)) {
            VEC_Normalize(&o->pathDirection, &o->pathDirection);
        }
        o->previousNode = prv;
        o->lateralOffset = Line_GetDistance(&o->base.pos, &p0, &p1);
        Sub_01ffd528((s32 *)&rel, &g->path->nodes[o->pathNode].pos, &o->base.pos);
        {
            const s16 *n = g->path->nodes[o->pathNode].side;
            nrm.x = n[0];
            nrm.y = n[1];
            nrm.z = n[2];
        }
        if (VEC_DotProduct(&rel, &nrm) > 0) {
            o->lateralOffset = -o->lateralOffset;
        }
        if (o->isDrifting != 0) {
            /* named pointer: keeps the offset out of the three loads */
            const VecFx32 *vel = &o->velocity;
            NormCopy_01ffd528(&v, vel);
        } else {
            Copy_01ffd528(&v, Fwd_01ffd528(o));
        }
        if (VEC_DotProduct(&o->pathDirection, &v) < -0x425) {
            o->wrongWayFrames++;
        } else {
            o->wrongWayFrames = 0;
        }
    }
    if (!Race_IsBeforeStart(gRace) && o->isFinished == 0) {
        if (NetManager_GetRemoteLinkType((u8 *)(*(void * *)data_027e018c))) {
            if (o->lapStart == 0) {
                o->lapStart = NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
            }
            u32 t = *(vu32 *)DSSHARED(0x02fffc3c);
            o->raceTime = o->netTimeOffset + t - NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
            o->lapTime = *(vu32 *)DSSHARED(0x02fffc3c) - o->lapStart;
        } else {
            o->lapTime++;
            o->raceTime++;
        }
    }
    if (o->base.onGround != 0) {
        o->crossedLineOffTrack = 0;
    }
    if (flag == 1 && o->isFinished == 0) {
        if (o->base.onGround == 0 && Abs_01ffd528(o->lateralOffset) > lim) {
            o->crossedLineOffTrack = 1;
        } else if (o->lapDirection == 1) {
            if ((*(G94_01ffd528 * *)&gTrackTable)->tab[(*(G94_01ffd528 * *)&gTrackTable)->cur].f24 == 0) {
                Racer_CompleteLap((Obj_0202ab14 *)o);
                mgr->Lap(o);
            }
        }
    }
    if (flag != 0 && o->crossedLineOffTrack == 0) {
        o->lapDirection = flag;
    }
}

#pragma thumb reset

