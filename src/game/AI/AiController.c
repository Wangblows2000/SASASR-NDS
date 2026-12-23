#include <nitro/types.h>
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Items/Pickup.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_atan.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Ctl_0201a75c Ctl_0201a75c;
typedef struct Ent_02019818 Ent_02019818;
typedef struct Mtx_02019818 Mtx_02019818;
typedef struct Obj_0201a424 Obj_0201a424;
typedef struct Param_0201a424 Param_0201a424;
typedef struct Racer_0201a75c Racer_0201a75c;
typedef struct Sel_02019818 Sel_02019818;
typedef struct UnkStruct_027e0064_AiController_ctor UnkStruct_027e0064_AiController_ctor;
typedef struct UnkSub_0201ac04 UnkSub_0201ac04;

struct Obj_0201a424 {
    u8 pad0[4];
    VecFx32 pos;
    u8 pad10[0x54 - 0x10];
    s32 f54;
    u8 pad58[0x80 - 0x58];
    s32 f80;
};

struct Param_0201a424 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    u8 pad1c[4];
};

struct UnkSub_0201ac04 {
    u8 pad0[0x18];
    VecFx32 dir;
};

struct Ctl_0201a75c {
    u8 pad0[0x8c];
    s32 f8c;
};

struct Racer_0201a75c {
    u8 pad0[0x120];
    u8 f120;
    u8 pad121[0x6a0 - 0x121];
    Ctl_0201a75c *f6a0;
    u8 pad6a4[0x814 - 0x6a4];
    s32 f814;
    u8 pad818[0x834 - 0x818];
    s32 f834;
    u8 pad838[0x878 - 0x838];
    s32 f878;
    u8 pad87c[0x8a0 - 0x87c];
    s32 f8a0;
    u8 pad8a4[0x938 - 0x8a4];
    s32 f938;
    u8 pad93c[0xa80 - 0x93c];
    Random rng;
    u8 pada98[0xad0 - 0xa98];
    s32 fad0;
    u8 padad4[0xb50 - 0xad4];
    s32 fb50;
    u8 padb54[0xb58 - 0xb54];
    s32 fb58;
};

struct Mtx_02019818 { fx32 m[3][3]; };

struct Ent_02019818 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
};

struct Sel_02019818 {
    s32 f0;
    u8 pad4[0xc - 4];
    Ent_02019818 *fc;
};

struct UnkStruct_027e0064_AiController_ctor { u8 pad0[0xb14]; u32 fb14; };

#pragma thumb on
AiController *AiController_ctor(AiController *p, UnkStruct_02019530_owner *owner) {
    p->prevPos.x = 0;
    p->vtable = AiController_vtable;
    p->targetNode = -1;
    p->recoverForward = 0;
    p->prevPos.y = 0;
    p->prevPos.z = 0;
    p->prevVelocity.x = 0;
    p->prevVelocity.y = 0;
    p->prevVelocity.z = 0;
    p->lastPos.x = 0;
    p->lastPos.y = 0;
    p->lastPos.z = 0;
    p->recoverTimer = 0;
    p->stuckCount = 0;
    p->target = 0;
    p->racer = (Racer *)owner;
    p->updateCounter = owner->f69c;
    p->boostStart = 0;
    p->baseSpeedFactor = 0x1000;
    p->speedFactor = 0x1000;
    p->flags = 0x23;
    p->linkMask = 0x55555555;
    p->noPickupDelay = 0;
    p->role = 1;
    p->boostStart = 0;
    p->firstUpdate = 1;
    p->fireBackTimer = 0;
    p->driveWhenEliminated = 0;
    p->pickupDelay = 0;
    p->fireHoldCount = 0;
    AiController_SetDifficulty(p, (*(UnkStruct_027e0064_AiController_ctor * *)&gGameData)->fb14);
    return p;
}

void AiController_SetDifficulty(AiController *p, s32 lv) {
    if (lv < 0) {
        lv = 0;
    }
    if (lv > 2) {
        lv = 2;
    }
    p->difficulty = lv;
    switch (lv) {
    case 0:
        p->flags = 0xb2;
        p->baseSpeedFactor = 0xf33;
        p->aheadDistance[0] = 5;
        p->aheadDistance[1] = 0x14;
        p->aheadDistance[2] = 0x78;
        p->behindDistance[0] = 0x14;
        p->behindDistance[1] = 0x28;
        p->behindDistance[2] = 0xf0;
        break;
    case 1:
        p->flags = 0xb3;
        p->baseSpeedFactor = 0x1000;
        p->aheadDistance[0] = 5;
        p->aheadDistance[1] = 0x14;
        p->aheadDistance[2] = 0xd2;
        p->behindDistance[0] = 0x14;
        p->behindDistance[1] = 0x28;
        p->behindDistance[2] = 0x96;
        break;
    case 2:
        p->flags = 0xb3;
        p->baseSpeedFactor = 0x1000;
        p->aheadDistance[0] = 5;
        p->aheadDistance[1] = 0x14;
        p->aheadDistance[2] = 0xf0;
        p->behindDistance[0] = 0x14;
        p->behindDistance[1] = 0x28;
        p->behindDistance[2] = 0x78;
        break;
    }
}

static inline u32 Rand_02019698(Racer *c, u32 max) {
    c->random.x = c->random.mul * c->random.x + c->random.add;
    if (max == 0) {
        return (u32)(c->random.x >> 32);
    }
    return (u32)(((c->random.x >> 32) * max) >> 32);
}

void AiController_SetRole(AiController *p, s32 mode) {
    if (*(s32 *)((*(u8 * *)&gGameData) + 0xb08) != 0) {
        return;
    }
    p->role = mode;
    if (mode == 0) {
        p->baseSpeedFactor -= 0x33;
    }
    if (p->role != 2) {
        return;
    }
    switch (p->difficulty) {
    case 0:
        p->baseSpeedFactor += 0x66;
        if (Rand_02019698(p->racer, 100) < 50) {
            p->boostStart = 1;
        }
        break;
    case 1:
        p->baseSpeedFactor += 0x9a;
        if (Rand_02019698(p->racer, 100) < 75) {
            p->boostStart = 1;
        }
        break;
    case 2:
        p->baseSpeedFactor += 0xcd;
        p->boostStart = 1;
        break;
    }
}

static inline s32 FollowLink_02019790(AiController *p, Track *g, s32 id)
{
    s32 j;
    if (g->path->nodes[id].flags & 8) {
        for (j = 0; j < g->path->linkCount; j++) {
            if (id == g->path->links[j].from && (p->linkMask & (1 << j))) {
                return g->path->links[j].to;
            }
        }
    }
    return id;
}

s32 AiController_AdvancePathNode(AiController *p, s32 id, s32 n)
{
    s32 i;
    Track *g = gTrack;
    for (i = 0; i < n; i++) {
        s32 prev = id;
        id = FollowLink_02019790(p, g, id);
        if (prev == id) {
            id = Track_GetNextPathNode(g, id);
        }
    }
    return id;
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#define MAX_02019818(a, b) ((a) >= (b) ? (a) : (b))
#define FXMUL_02019818(a, b) ((fx32)(((u64)(s64)(a) * (u64)(s64)(b) + 0x800ULL) >> 12))

#pragma optimization_level 3
#pragma thumb on
static inline fx32 Abs_02019818(fx32 a) { return a < 0 ? -a : a; }

static inline fx32 AbsDiff_02019818(fx32 a, fx32 b) { b = a - b; return b < 0 ? -b : b; }
static inline u32 Rand_02019818(Racer *c, u32 max)
{
    c->random.x = c->random.mul * c->random.x + c->random.add;
    if (max == 0) {
        return (u32)(c->random.x >> 32);
    }
    return (u32)(((c->random.x >> 32) * max) >> 32);
}

static inline s32 Side_02019818(Track *w, s32 i)
{
    if (w->path->nodes[i].flags & 1) return 1;
    if (w->path->nodes[i].flags & 2) return 2;
    return 0;
}
static inline BOOL AbsGt_02019818(fx32 a, const s32 *l)
{
    return Abs_02019818(a) > *l;
}

static inline BOOL AbsLt_02019818(fx32 a, const s32 *l)
{
    return Abs_02019818(a) < *l;
}

static inline void SetV_02019818(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Out_02019818(AiController *p, fx32 steer, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10)
{
    fx32 s = steer;
    ((void (*)(Racer *, fx32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32))Racer_ApplyInputs)(p->racer, &s, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

void AiController_Update(AiController *p)
{
    VecFx32 tgt;
    Mtx_02019818 m;
    VecFx32 fwd;
    VecFx32 off;
    VecFx32 off2;
    VecFx32 nv;
    VecFx32 dv;
    s32 behind;
    Racer *best;
    u8 f4c, f48, f44, f40, f3c;
    s32 old;
    s32 mode;
    fx32 scale;
    fx32 steer;
    fx32 bd;
    u8 f24, f20;
    s32 dist;
    fx32 ang;
    s32 i;

    if (p->racer->isEliminated != 0 && p->driveWhenEliminated == 0) {
        Out_02019818(p, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    if (p->firstUpdate != 0) {
        p->firstUpdate = 0;
        if ((u32)(p->racer->gridIndex - 1) <= 1) {
            AiController_SetRole(p, 2);
        }
        if (p->racer->gridIndex == 3) {
            AiController_SetRole(p, 0);
        }
    }
    behind = 0;
    if (gRacers[0]->racePosition > p->racer->racePosition) {
        behind = 1;
    }
    if (gRace->state == 1) {
        s32 a = 0;
        if (p->racer->engineRevs < kAiTuning.f4c && behind) {
            a = p->boostStart;
        }
        Out_02019818(p, 0, a, 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    if (++p->updateCounter < 5) {
        return;
    }
    p->updateCounter = 0;
    if (VEC_Distance(&p->lastPos, &p->racer->base.pos) < 0x19a && p->racer->state != 3) {
        p->stuckCount++;
    } else {
        p->stuckCount = 0;
    }
    if (p->racer->isFinished != 0) {
        p->flags = 2;
        p->baseSpeedFactor = 0x800;
    }
    p->lastPos.x = p->racer->base.pos.x;
    p->lastPos.y = p->racer->base.pos.y;
    p->lastPos.z = p->racer->base.pos.z;
    scale = 0x1000;
    if (p->flags & 0x70) {
        s32 base;
        s32 d;
        s32 w;
        u32 fl;
        best = gRacers[0];
        if (!(p->flags & 0x40)) {
            s32 rank = p->racer->racePosition;
            s32 j;
            s32 n;
            if (behind) {
                if (rank < 6) {
                    rank++;
                }
            } else if (rank > 1) {
                rank--;
            }
            n = gRace->racerCount;
            for (j = 0; j < n; j++) {
                Racer *o = gRacers[j];
                if (rank == o->racePosition) {
                    best = o;
                    break;
                }
            }
        }
        base = ((s32 (*)(Racer *))Racer_GetPathDistance)(best);
        if (p->flags & 0x40) {
            base += 0x898000;
        }
        d = Racer_GetCompletedLaps((s32)p->racer) - Racer_GetCompletedLaps((s32)best);
        w = gTrack->length;

        { s32 q = ((s32 (*)(Racer *))Racer_GetPathDistance)(p->racer); dist = (q + d * w - base) >> 19; }

        fl = p->flags;
        if ((fl & 0x20) && dist > p->aheadDistance[0]) {
            dist -= p->aheadDistance[0];
            if (dist > p->aheadDistance[1]) {
                dist = p->aheadDistance[1];
            }
            scale = 0x1000 - (dist << 12) / p->aheadDistance[2];
        }
        if (fl & 0x10) {
            if (dist < -p->behindDistance[0]) {
                dist += p->behindDistance[0];
                if (dist < -p->behindDistance[1]) {
                    dist = -p->behindDistance[1];
                }
                scale = 0x1000 - (dist << 12) / p->behindDistance[2];
            }
            if (dist < 0 && kAiTuning.f48 == scale) {
                scale = 0xf9a;
            }
        }
    }
    p->speedFactor = FX_Mul(p->baseSpeedFactor, scale);
    steer = 0;
    f20 = 0;
    f24 = 0;
    f4c = 0;
    f48 = 0;
    f44 = 0;
    f40 = 0;
    f3c = 0;
    if (p->recoverTimer != 0) {
        f24 = p->recoverForward;
        if (f24 == 0) {
            f20 = 1;
        }
        p->recoverTimer--;
    } else {
        Diff_02019818 *e;
        s32 near;
        if (p->targetNode == steer - 1) {
            p->targetNode = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)&p->racer->base.pos);
        }
        {
            VecFx32 *v = &gTrack->path->nodes[p->targetNode].pos;
            tgt.x = v->x;
            tgt.y = v->y;
            tgt.z = v->z;
            old = p->targetNode;
        }
        if (p->target == 0) {
            if (p->racer->isReversing == 0) {
                s32 lvl = ((fx32 (*)(fx32, fx32))FX_Div)(p->racer->speed, kAiTuning.f44) >> 12;
                u32 fl;
                if (lvl < 1) {
                    lvl = 1;
                }
                if (lvl > 5) {
                    lvl = 5;
                }
                p->targetNode = AiController_AdvancePathNode(p, p->racer->pathNode, lvl);
                fl = p->flags;
                if (fl & 4) {
                    mode = 0;
                } else if (fl & 8) {
                    mode = 2;
                } else {
                    mode = 1;
                }
                if ((p->flags & 1)) {
                    if (p->racer->speed > kAiTuning.f40) {
                        Track *w = gTrack;
                        switch (Side_02019818(w, p->targetNode)) {
                        case 1:
                            mode = 0;
                            break;
                        case 2:
                            mode = 2;
                            break;
                        }
                    }
                }
                if (fl & 2) {
                    if (p->racer->allStarTimer <= 0) {
                        bd = 0xfa000;
                        for (i = 0; i < gRace->racerCount; i++) {
                            Racer *o = gRacers[i];
                            Racer *me = p->racer;
                            fx32 dx, dy, dz, dd;
                            if (o == me) {
                                continue;
                            }

                            dx = AbsDiff_02019818(me->base.pos.x, o->base.pos.x);
                            dy = AbsDiff_02019818(me->base.pos.y, o->base.pos.y);
                            dz = AbsDiff_02019818(me->base.pos.z, o->base.pos.z);
                            dd = MAX_02019818(dx, MAX_02019818(dy, dz));

                            if (dd < bd && !Racer_IsAheadOnTrack(me, o)) {
                                bd = dd;
                                if (o->lateralOffset > kAiTuning.f3c) {
                                    mode = 0;
                                } else if (o->lateralOffset < kAiTuning.f38) {
                                    mode = 2;
                                } else if (p->racer->lateralOffset > kAiTuning.f34) {
                                    mode = 2;
                                } else {
                                    mode = 0;
                                }
                            }
                        }
                    }
                }
                {
                    VecFx32 *v = &gTrack->path->nodes[p->targetNode].pos;
                    tgt.x = v->x;
                    tgt.y = v->y;
                    tgt.z = v->z;
                }
                switch (mode) {
                case 0: {
                    PathNode *t = &gTrack->path->nodes[p->targetNode];
                    s16 *n = t->side;
                    fx32 k = kAiTuning.f30;
                    SetV_02019818((s32 *)&off, FXMUL_02019818(n[0], k), FXMUL_02019818(n[1], k), FXMUL_02019818(n[2], k));
                    tgt.x -= off.x;
                    tgt.y -= off.y;
                    tgt.z -= off.z;
                    break;
                }
                case 2: {
                    PathNode *t = &gTrack->path->nodes[p->targetNode];
                    s16 *n = t->side;
                    fx32 k = kAiTuning.f2c;
                    SetV_02019818((s32 *)&off2, FXMUL_02019818(n[0], k), FXMUL_02019818(n[1], k), FXMUL_02019818(n[2], k));
                    tgt.x += off2.x;
                    tgt.y += off2.y;
                    tgt.z += off2.z;
                    break;
                }
                }
            }
            if (old != p->targetNode && p->targetNode == 0) {
                p->linkMask = Rand_02019818(p->racer, 0xffffffff);
            }
            if (p->racer->heldPickup == 0) {
                AiController_FindTarget(p, 1, old);
            }
            if (p->target == 0) {
                AiController_FindTarget(p, 0, old);
            }
        } else {
            tgt.x = p->target->position.x;
            tgt.y = p->target->position.y;
            tgt.z = p->target->position.z;
        }
        tgt.x -= p->racer->base.pos.x;
        tgt.y -= p->racer->base.pos.y;
        tgt.z -= p->racer->base.pos.z;
        MTX_Inverse33((const Mtx33_020cc88c *)&(*(Mtx_02019818 *)&p->racer->base.bodyRot), (Mtx33_020cc88c *)&m);
        MTX_MultVec33(&tgt, (const fx32 *)&m, &tgt);
        ang = FX_Atan2(tgt.x, tgt.z);
        if (ang > kAiTuning.f28) {
            ang -= 0x6488;
        }

        if (AbsLt_02019818(ang, &(*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->difficulty])).f0)) {
            if (AbsLt_02019818(ang, &(*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->difficulty])).f4) || p->racer->speed < kAiTuning.f0) {
                f24 = 1;
            } else if (AbsGt_02019818(ang, (*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->difficulty])).f8)) {
                f20 = 1;
            }
            e = &sAiDifficultyParams[p->difficulty];
            steer = FX_Mul(-ang, e->f10);
            {
                s32 ok = 1;
                if (*(volatile s32 *)&(*(Sel_02019818 * *)&gTrackTable)->fc[(*(Sel_02019818 * *)&gTrackTable)->f0].f18 == 2 &&
                    *(volatile s32 *)&(*(Sel_02019818 * *)&gTrackTable)->fc[(*(Sel_02019818 * *)&gTrackTable)->f0].f1c == 2) {
                    ok = 0;
                }
                if (*(volatile s32 *)&(*(Sel_02019818 * *)&gTrackTable)->fc[(*(Sel_02019818 * *)&gTrackTable)->f0].f18 == 5 &&
                    *(volatile s32 *)&(*(Sel_02019818 * *)&gTrackTable)->fc[(*(Sel_02019818 * *)&gTrackTable)->f0].f1c == 2) {
                    ok = 0;
                }
                if (ok) {
                    s32 k = p->targetNode;
                    Racer *r;
                    near = 0;
                    for (i = 0; i < 2; i++) {
                        near = ((Side_02019818(gTrack, k) != 0) | near) != 0;
                        k = Track_GetPrevPathNode(gTrack, k);
                    }
                    if (AbsGt_02019818(ang, &(*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->difficulty])).f8[1]) && near) {
                        f4c = 1;
                        if ((p->flags & 0x80) && p->racer->isDrifting == 0) {
                            steer = FX_Mul(steer, 0xa000);
                        }
                    }
                    r = p->racer;
                    if (r->isDrifting != 0 && near) {
                        f4c = 1;
                    }
                    if (r->isDrifting != 0 && r->useSurfaceGravity != 0) {
                        f4c = 1;
                    }
                    if (p->difficulty == 2 && r->isDrifting != 0 && r->driftTime >= r->boostTime[1]) {
                        if (Rand_02019818(r, 100) < 0x14) {
                            f4c = 0;
                        }
                    }
                }
            }
        } else {
            f20 = 1;
            if (tgt.x > 0) {
                steer = -0x1000;
            } else {
                steer = f20 << 12;
            }
        }
        if (p->target != 0) {
            if (p->racer->isDrifting != 0) {
                p->target = 0;
            } else {
                if (ang < 0) {
                    ang = -ang;
                }
                if (ang > kAiTuning.f20) {
                    p->target = 0;
                } else {
                    Racer *r = p->racer;
                    fx32 dx, dy, dz, dd;

                    dx = AbsDiff_02019818(p->racer->base.pos.x, p->target->position.x);
                    dy = AbsDiff_02019818(p->racer->base.pos.y, p->target->position.y);
                    dz = AbsDiff_02019818(p->racer->base.pos.z, p->target->position.z);
                    dd = MAX_02019818(dx, MAX_02019818(dy, dz));
                    if (dd < 0x50000) {
                        p->target = 0;
                    }
                }
            }
        }
        if (p->racer->isReversing != 0) {
            steer = -steer;
        }
        {
            s32 hit = 0;
            Mtx_02019818 *mm = &(*(Mtx_02019818 *)&p->racer->base.bodyRot);
            VecFx32 *v = (VecFx32 *)mm->m[2];
            fwd.x = v->x;
            fwd.y = v->y;
            fwd.z = v->z;
            if (VEC_DotProduct(&p->racer->base.wallNormal, &fwd) < kAiTuning.f1c) {
                hit = 1;
            }
            if (hit) {
                f3c = 1;
                if (p->recoverTimer > 0) {
                    p->recoverTimer = 0;
                } else {
                    p->recoverTimer = 0xc;
                    p->recoverForward = f24 == 0 ? f3c : 0;
                }
            }
        }
        if (p->stuckCount >= 10) {
            p->recoverTimer = 0x18;
            p->recoverForward = f24 == 0 ? 1 : 0;
            p->targetNode = -1;
        }
    }
    if (p->racer->isDrifting != 0) {
        Racer *r = p->racer;
        s32 idx;
        fx32 d;
        fx32 a;
        PathNode *t;
        f24 = 1;
        idx = r->pathNode;
        t = &gTrack->path->nodes[idx];
        {
            s16 *n = t->side;
            nv.x = n[0];
            nv.y = n[1];
            nv.z = n[2];
        }
        {
            Mtx_02019818 *mm = &(*(Mtx_02019818 *)&r->base.rot);
            d = VEC_DotProduct(&nv, (VecFx32 *)mm->m[2]);
        }
        if (d < kAiTuning.f18) {
            d = -0x1000;
        } else if (d > kAiTuning.f14) {
            d = 0x1000;
        }
        a = (fx32)(((u64)FX_AcosIdx(d) * 0x6487fULL + 0x80000ULL) >> 20) - 0x1922;
        d = ((fx32 (*)(fx32, fx32))FX_Div)(p->racer->lateralOffset, kAiTuning.f10);
        if (d > kAiTuning.f24) {
            d = 0xc00;
        }
        if (d < kAiTuning.f8) {
            d = -0xc00;
        }
        if (Side_02019818(gTrack, idx) == 1) {
            d += 0xc91;
        } else {
            d -= 0xc91;
        }
        steer = -(d - a);
    }
    if (p->fireHoldCount > 0) {
        p->pickupDelay = 0;
    }
    if (p->pickupDelay > 0) {
        p->pickupDelay--;
    }
    if (p->pickupDelay == 0) {
        f40 = ((u8 (*)(AiController *))AiController_ShouldUsePickup)(p);
    }
    if (f40 != 0) {
        AiController_ResetPickupDelay(p);
    }
    if (p->fireBackTimer > 0) {
        p->fireBackTimer--;
        f48 = 1;
    }
    if (p->racer->flippedViewTimer > 0 || p->racer->smokeTimer > 0) {
        if (Rand_02019818(p->racer, 100) < 0x19) {
            steer = -steer;
        }
    }
    if (p->racer->base.onGround == 0 && p->racer->jumpState != 0) {
        Racer *r = p->racer;
        if (Rand_02019818(r, 100) < (*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->difficulty])).f1c) {
            r = p->racer;
            SetV_02019818((s32 *)&dv, r->base.pos.x - r->jumpTarget.x, r->base.pos.y - r->jumpTarget.y, r->base.pos.z - r->jumpTarget.z);
            if (VEC_Mag(&dv) > kAiTuning.f4) {
                f44 = 1;
            }
        }
    }
    if (p->racer->isFinished != 0) {
        f4c = 0;
        f40 = 0;
        f44 = 0;
    }
    if (p->racer->spinOutTimer != 0) {
        steer = 0;
        f24 = 0;
        f20 = 0;
        f4c = 0;
        f40 = 0;
        f44 = 0;
    }

    Out_02019818(p, steer, f24, (f20 | f4c) != 0, f4c, 0, f48, 0, f44, f40, 0);
    if (f3c != 0) {
        Racer_ResetPathNode((s32)p->racer);
    }
}
#pragma thumb reset
#pragma optimization_level reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#define ABS_0201a424(x) ((x) < 0 ? -(x) : (x))

#pragma thumb on
static inline void SetV_0201a424(s32 *out, s32 x, s32 y, s32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void SubV_0201a424(VecFx32 *out, const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 r;
    SetV_0201a424((s32 *)&r, a->x - b->x, a->y - b->y, a->z - b->z);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

void AiController_FindTarget(AiController *o, s32 mode, s32 id)
{
    VecFx32 t;
    VecFx32 b;
    s32 n;
    fx32 dist;
    fx32 best;
    s32 chance;
    Racer *r;
    s32 i;

    if (mode == 0) {
        chance = (*(Param_0201a424 *)((u32)&sAiDifficultyParams[o->difficulty])).f14;
        n = gRace->boostPadCount;
    } else {
        chance = (*(Param_0201a424 *)((u32)&sAiDifficultyParams[o->difficulty])).f18;
        n = gRace->pickupCount;
    }
    if (chance <= 0) {
        return;
    }
    r = o->racer;
    if (r->isFinished != 0 || id == o->targetNode) {
        return;
    }
    r->random.x = r->random.mul * r->random.x + r->random.add;
    if ((u32)(((r->random.x >> 32) * 100) >> 32) >= chance) {
        return;
    }
    best = 0x7fffffff;
    for (i = 0; i < n; i++) {
        Obj_0201a424 *e;
        s32 k;
        if (mode == 0) {
            e = (Obj_0201a424 *)gRace->boostPads[i];
            k = e->f54;
        } else {
            e = (Obj_0201a424 *)gRace->pickups[i];
            k = e->f80;
        }
        if (k == o->targetNode) {
            SubV_0201a424(&t, &e->pos, &o->racer->base.pos);
            dist = VEC_Mag(&t);
            if (dist < best) {
                s32 j;
                for (j = 0; j < 3; j++) {
                    k = Track_GetNextPathNode(gTrack, k);
                }
                SubV_0201a424(&b, &gTrack->path->nodes[k].pos, &e->pos);
                VEC_Normalize(&t, &t);
                VEC_Normalize(&b, &b);
                if (ABS_0201a424(VEC_DotProduct(&t, &b)) > 0xb50) {
                    o->target = (Entity *)e;
                    best = dist;
                }
            }
        }
    }
}

void AiController_OnPickupReceived(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    AiController_ResetPickupDelay((AiController *)p0);
}

static inline u32 Rand_0201a5e4(Racer *c, u32 max) {
    c->random.x = c->random.mul * c->random.x + c->random.add;
    if (max == 0) {
        return (u32)(c->random.x >> 32);
    }
    return (u32)(((c->random.x >> 32) * max) >> 32);
}

void AiController_ResetPickupDelay(AiController *p) {
    Racer *o;
    p->pickupDelay = 2;
    if (p->noPickupDelay != 0) {
        return;
    }
    o = p->racer;
    switch (o->heldPickup) {
    case 7:
    case 8:
    case 10:
        p->pickupDelay = (Rand_0201a5e4(o, 0x3c) + 0x3c) / 5;
        break;
    case 9:
        p->pickupDelay = (Rand_0201a5e4(o, 0x78) + 0x78) / 5;
        break;
    case 13:
    case 14:
    case 15:
        p->pickupDelay = (Rand_0201a5e4(o, 0x78) + 0x78) / 5;
        break;
    case 3:
        p->pickupDelay = (Rand_0201a5e4(o, 0xb4) + 0x3c) / 5;
        break;
    case 4:
    case 16:
        p->pickupDelay = (Rand_0201a5e4(o, 0x78) + 0x3c) / 5;
        break;
    case 18:
        p->pickupDelay = (Rand_0201a5e4(o, 0x3c) + 0x3c) / 5;
        break;
    }
    switch (p->difficulty) {
    case 0:
        p->pickupDelay += 0x78;
        break;
    case 1:
        p->pickupDelay += 0x3c;
        break;
    case 2:
        break;
    }
}

#pragma thumb reset

static inline u32 Rand_0201a75c(Random *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline void TryBoost_0201a75c(AiController *p)
{
    Racer_0201a75c *r;
    if (p->difficulty == 2) {
        r = (Racer_0201a75c *)p->racer;
        if (r->fb58 < gRace->racerCount - 2 && Rand_0201a75c(&r->rng, 100) < 20) {
            p->fireBackTimer = 2;
        }
    }
}

/* 0 = plain, 1/2 = attribute bit that blocks the action; re-read per test. */
static inline s32 GetBlock_0201a75c(Track *w, s32 i)
{
    if (w->path->nodes[i].flags & 1) {
        return 1;
    }
    if (w->path->nodes[i].flags & 2) {
        return 2;
    }
    return 0;
}

#pragma thumb on

BOOL AiController_ShouldUsePickup(AiController *p)
{
    Racer_0201a75c *racer = (Racer_0201a75c *)p->racer;
    s32 st = racer->f938;
    BOOL ret;

    if (racer->f878 == 0 || st == 0) {
        return FALSE;
    }
    if (racer->f120 == 0 && racer->fad0 != 0) {
        return FALSE;
    }
    ret = FALSE;
    switch (st) {
    case 1:
    case 2:
        if (racer->f814 == 0 && GetBlock_0201a75c(gTrack, racer->fb50) == 0) {
            ret = TRUE;
        }
        break;
    case 6:
    case 8:
    case 14:
        p->fireHoldCount++;
        if (p->fireHoldCount > 30) {
            TryBoost_0201a75c(p);
            ret = FALSE;
            p->fireHoldCount = 0;
        } else {
            ret = TRUE;
        }
        break;
    case 13:
    case 15:
        if (racer->f120 != 0) {
            ret = TRUE;
        }
        break;
    case 5: {
        TryBoost_0201a75c(p);
        {
            fx32 a;
            fx32 b;
            b = 0xb33;
            a = 0x3e8000;
            if (AiController_IsRacerInRange(p, &a, &b)) {
                ret = TRUE;
            }
        }
        break;
    }
    case 3:
        ret = TRUE;
        break;
    case 7:
    case 10: {
        Racer_0201a75c *found;
        s32 rank;
        s32 i;
        s32 n;
        TryBoost_0201a75c(p);
        racer = (Racer_0201a75c *)p->racer;
        rank = racer->fb58;
        if (rank <= 1 && p->fireBackTimer == 0) {
            break;
        }
        ret = TRUE;
        if (p->fireBackTimer != 0) {
            break;
        }
        found = NULL;
        i = 0;
        n = gRace->racerCount;
        for (; i < n; i++) {
            Racer_0201a75c *e = (Racer_0201a75c *)gRacers[i];
            if (e != racer && e->fb58 == rank - 1) {
                found = e;
                break;
            }
        }
        if (found == NULL) {
            break;
        }
        if (found->f8a0 < 400) {
            ret = FALSE;
            AiController_ResetPickupDelay(p);
            break;
        }
        if (found->f834 == 1 && found->f6a0->f8c == 2 && Rand_0201a75c(&racer->rng, 100) < 50) {
            ret = FALSE;
            AiController_ResetPickupDelay(p);
        }
        break;
    }
    case 9:
        if (racer->fb58 > 1) {
            ret = TRUE;
        }
        break;
    case 19:
        ret = FALSE;
        break;
    case 4:
    case 23:
    case 29: {
        fx32 a;
        fx32 b;
        b = -0x1000;
        a = 0xbe000;
        if (AiController_IsRacerInRange(p, &a, &b)) {
            ret = TRUE;
        }
        break;
    }
    case 11:
    case 12: {
        TryBoost_0201a75c(p);
        {
            fx32 a;
            fx32 b;
            b = 0xb33;
            a = 0x2ee000;
            if (AiController_IsRacerInRange(p, &a, &b)) {
                ret = TRUE;
            }
        }
        break;
    }
    case 22:
    case 24:
    case 28:
    case 30:
    case 32:
        if (racer->f814 == 0 && GetBlock_0201a75c(gTrack, racer->fb50) == 0) {
            ret = TRUE;
        }
        break;
    case 25:
    case 26:
    case 27: {
        fx32 a;
        fx32 b;
        b = 0x800;
        a = 0x4b0000;
        if (AiController_IsRacerInRange(p, &a, &b)) {
            ret = TRUE;
        }
        break;
    }
    case 20:
    case 21:
        ret = FALSE;
        break;
    default:
        ret = TRUE;
        break;
    }
    return ret;
}

static inline void Set_0201ac04(VecFx32 *d, fx32 x, fx32 y, fx32 z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline s32 Abs_0201ac04(s32 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}

#define MAX_0201ac04(a, b) ((a) >= (b) ? (a) : (b))

static inline s32 Dist_0201ac04(const s32 *a, const s32 *b) {
    s32 dx = Abs_0201ac04(a[0] - b[0]);
    s32 dy = Abs_0201ac04(a[1] - b[1]);
    s32 dz = Abs_0201ac04(a[2] - b[2]);
    return MAX_0201ac04(dx, MAX_0201ac04(dy, dz));
}

static inline void Copy_0201ac04(const VecFx32 *a, VecFx32 *d) {
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static inline void GetDir_0201ac04(const UnkSub_0201ac04 *a, VecFx32 *d) {
    const VecFx32 *s = &a->dir;
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Neg_0201ac04(const VecFx32 *a, s32 *d) {
    Set_0201ac04((VecFx32 *)d, -a->x, -a->y, -a->z);
}

BOOL AiController_IsRacerInRange(AiController *p, s32 *dist, s32 *thr) {
    VecFx32 v;
    VecFx32 w;
    BOOL found = FALSE;
    s32 i;
    Racer *e;
    Racer *s;

    for (i = 0; i < *(s32 *)((*(u8 * *)&gRace) + 0x774); i++) {
        e = gRacers[i];
        s = p->racer;
        if (e == s) {
            continue;
        }
        if (*dist <= Dist_0201ac04((s32 *)&e->base.pos, (s32 *)&s->base.pos)) {
            continue;
        }
        if (kAiTuning.fc == *thr) {
            found = TRUE;
            break;
        }
        Set_0201ac04(&v, e->base.pos.x - s->base.pos.x, e->base.pos.y - s->base.pos.y, e->base.pos.z - s->base.pos.z);
        if (v.x == 0 && v.y == 0 && v.z == 0) {
            continue;
        }
        VEC_Normalize(&v, &v);
        {
            UnkSub_0201ac04 *sb = &(*(UnkSub_0201ac04 *)&p->racer->base.rot);
            GetDir_0201ac04(sb, &w);
        }
        if (p->fireBackTimer != 0) {
            VecFx32 t;
            Neg_0201ac04(&w, (s32 *)&t);
            Copy_0201ac04(&t, &w);
        }
        if (*thr < VEC_DotProduct(&w, &v)) {
            found = TRUE;
            break;
        }
    }
    return found;
}

void AiController_Reset(AiController *p) {
    u32 v;
    p->recoverTimer = 0;
    p->targetNode = -1;
    p->target = 0;
    p->stuckCount = 0;
    v = 0;
    Racer_ApplyInputs(p->racer, &v, 1, 0, 0, 0, 0, 0, 0, 0, 0);
}

void AiController_dtor(void) {
}

void _ZdlPv(void *p);

s32 AiController_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

