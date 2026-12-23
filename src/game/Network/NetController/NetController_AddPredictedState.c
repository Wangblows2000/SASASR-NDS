#include <nitro/types.h>
#include "w79/pkt.h"

typedef struct { fx32 m[9]; } Mtx33_0201b3e8;

typedef struct Net_0201b3e8 Net_0201b3e8;
typedef struct {
    void (*fn[24])(void);
    void (*Send)(Net_0201b3e8 *self, Rec_w79 *r, Racer_w79 *racer);
} NetVt_0201b3e8;
struct Net_0201b3e8 {
    NetVt_0201b3e8 *vt;
};

typedef struct {
    u8 pad0[0x60];
    Net_0201b3e8 *f60;
} Mgr_0201b3e8;

extern void *data_027e018c;
extern Mgr_0201b3e8 *gRace;
void *NetManager_GetSession(void *);
u32 NetSession_GetStartTime(void *);
void Quat_FromMtx33(Quat_w79 *q, const Mtx33_0201b3e8 *m);
void Quat_Pack(u16 *out, Quat_w79 *q);
void NetController_AddState(Hist_w79 *o, Pkt_w79 *p, s32 a, s32 b);

#pragma thumb on
static inline s32 Now_0201b3e8(void)
{
    u32 now = *(vu32 *)0x02fffc3c;
    return now - NetSession_GetStartTime(NetManager_GetSession(data_027e018c));
}

static inline u32 Lap_0201b3e8(Racer_w79 *r, s32 k)
{
    return r->f874 > 10 ? r->f894[k] : r->fba0;
}

static inline void Copy_0201b3e8(Vec_w79 *d, const Vec_w79 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Fill_0201b3e8(Rec_w79 *rec, Hist_w79 *o)
{
    Quat_w79 q;
    rec->time = Now_0201b3e8();
    Copy_0201b3e8(&rec->pos, &o->racer->pos);
    Copy_0201b3e8(&rec->vel, &o->racer->fa60);
    Copy_0201b3e8(&rec->rot, &o->racer->fa6c);
    Quat_FromMtx33(&q, (Mtx33_0201b3e8 *)&o->racer->f10);
    Quat_Pack(&rec->q[0], &q);
}

#pragma opt_propagation off
void NetController_AddPredictedState(Hist_w79 *o)
{
    s32 t;
    s32 i;
    Ent_w79 *e;
    Pkt_w79 pkt;
    Pkt_w79 *p;
    Rec_w79 *rec;

    if (o->f8b4 != 0) {
        return;
    }
    o->f8b4 = 4;
    i = 29;
    t = Now_0201b3e8();
    for (; i > 0 && t < o->ents[i]->time; i--) {
    }
    e = o->ents[i];
    if (e->time < 0 || e->flag) {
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
    p->r.fa.a0 = o->racer->f938;
    p->r.fa.a11 = o->racer->f878;
    p->r.fa.a5 = 0x3f;
    p->r.fa.a13 = 0;
    p->r.fa.a18 = Lap_0201b3e8(o->racer, 0);
    p->r.fa.a20 = Lap_0201b3e8(o->racer, 1);
    p->r.fa.a22 = Lap_0201b3e8(o->racer, 2);
    gRace->f60->vt->Send(gRace->f60, &p->r, o->racer);
    p->r.fb.b14 = 0;
    NetController_AddState(o, p, 1, 1);
    o->f8c0->f40 = -1;
}
#pragma thumb reset
