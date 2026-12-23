#include <nitro/types.h>
#include "game/Network/NetController.h"
#include "engine/Math/Quaternion.h"
#include "engine/types.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/types.h"

typedef struct Mgr_0201b3e8 Mgr_0201b3e8;
typedef struct NetVt_0201b3e8 NetVt_0201b3e8;
typedef struct Net_0201b3e8 Net_0201b3e8;

struct NetVt_0201b3e8 {
    void (*fn[24])(void);
    void (*Send)(Net_0201b3e8 *self, Rec_w79 *r, Racer *racer);
};

struct Net_0201b3e8 {
    NetVt_0201b3e8 *vt;
};

struct Mgr_0201b3e8 {
    u8 pad0[0x60];
    Net_0201b3e8 *f60;
};

#pragma thumb on

s32 _ZdlPv();

s32 NetController_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)NetController_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8c0);
    if (t0 != 0) {
        _ZdlPv(t0);
    }
    s32 t1 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    NetSession_ReplacePlayerDataCallback((UnkStruct_02042734 *)t1, (u32)p0, 0, 0);
    return (s32)p0;
}

s32 NetController_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)NetController_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8c0);
    if (t0 != 0) {
        _ZdlPv(t0);
    }
    s32 t1 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    NetSession_ReplacePlayerDataCallback((UnkStruct_02042734 *)t1, (u32)p0, 0, 0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

/* w79: state-history packets (NetController_AddPredictedState/0201b5f0/0201b884). C++-safe. */

/* unpacked state */

void NetController_AddState(NetController *o, Pkt_w79 *p, s32 a, s32 b);

#pragma thumb on
static inline s32 Now_0201b3e8(void)
{
    u32 now = *(vu32 *)DSSHARED(0x02fffc3c);
    return now - NetSession_GetStartTime(NetManager_GetSession((*(void * *)data_027e018c)));
}

static inline u32 Lap_0201b3e8(Racer *r, s32 k)
{
    return r->fireDelay > 10 ? r->netTargets[k] : r->netPlayer;
}

static inline void Copy_0201b3e8(VecFx32 *d, const VecFx32 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Fill_0201b3e8(Rec_w79 *rec, NetController *o)
{
    Quat q;
    rec->time = Now_0201b3e8();
    Copy_0201b3e8(&rec->pos, &o->racer->base.pos);
    Copy_0201b3e8(&rec->vel, &o->racer->velocity);
    Copy_0201b3e8(&rec->rot, &o->racer->acceleration);
    Quat_FromMtx33(&q, (const Mtx33_020378cc *)&o->racer->base.rot);
    Quat_Pack(&rec->q[0], &q);
}

#pragma opt_propagation off
void NetController_AddPredictedState(NetController *o)
{
    s32 t;
    s32 i;
    RacerStateEntry *e;
    Pkt_w79 pkt;
    Pkt_w79 *p;
    Rec_w79 *rec;

    if (o->predictTimer != 0) {
        return;
    }
    o->predictTimer = 4;
    i = 29;
    t = Now_0201b3e8();
    for (; i > 0 && t < o->sorted[i]->time; i--) {
    }
    e = o->sorted[i];
    if (e->time < 0 || e->isPredicted) {
        return;
    }
    p = &pkt;
    rec = &p->r;
    Fill_0201b3e8(rec, o);
    p->r.vel.x = 0;
    p->r.vel.y = 0;
    p->r.vel.z = 0;
    p->r.rot.x = 0;
    p->r.rot.y = 0;
    p->r.rot.z = 0;
    p->r.fa.a29 = 1;
    p->r.fa.a30 = 0;
    p->r.fa.a31 = 0;
    p->r.fb.b9 = 0;
    p->r.fb.b0 = 0;
    p->r.fb.b10 = 0;
    p->r.fb.b11 = 0;
    p->r.fb.b12 = 0;
    p->r.fb.b13 = 0;
    p->r.fa.a0 = o->racer->heldPickup;
    p->r.fa.a11 = o->racer->pickupCount;
    p->r.fa.a5 = 0x3f;
    p->r.fa.a13 = 0;
    p->r.fa.a18 = Lap_0201b3e8(o->racer, 0);
    p->r.fa.a20 = Lap_0201b3e8(o->racer, 1);
    p->r.fa.a22 = Lap_0201b3e8(o->racer, 2);
    (*(Mgr_0201b3e8 * *)&gRace)->f60->vt->Send((*(Mgr_0201b3e8 * *)&gRace)->f60, &p->r, o->racer);
    p->r.fb.b14 = 0;
    NetController_AddState(o, p, 1, 1);
    o->interpolator->snapshots[0].time = -1;
}
#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void GameMode_WriteRacerState(void) {
}

#pragma thumb reset

