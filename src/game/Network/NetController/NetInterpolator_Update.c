#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_0201ba44;
typedef struct { fx32 x, y, z, w; } Quat_0201ba44;
typedef struct { fx32 m[9]; } Mtx33_0201ba44;

typedef struct {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 rest : 30;
} Bits_0201ba44;

typedef struct {
    Vec_0201ba44 pos;   /* 0x00 */
    Vec_0201ba44 vel;   /* 0x0c */
    Vec_0201ba44 rot;   /* 0x18 */
    Quat_0201ba44 q;    /* 0x24 */
    Bits_0201ba44 fl;   /* 0x34 */
    u32 f38;
} State_0201ba44;

typedef struct {
    s32 time;
    u32 flag : 1;
    u32 flag_hi : 31;
    State_0201ba44 st;  /* 0x08 */
} Ent_0201ba44;

typedef struct {
    u8 pad0[4];
    Vec_0201ba44 pos;    /* 0x04 */
    Mtx33_0201ba44 mtx;  /* 0x10 */
    u8 pad34[0xb61 - 0x34];
    u8 fb61;
} Racer_0201ba44;

typedef struct {
    u8 pad0[4];
    Racer_0201ba44 *racer;
    u8 pad8[0x83c - 8];
    Ent_0201ba44 *ents[30];   /* 0x83c */
    u8 pad8b4[0x8bc - 0x8b4];
    u8 f8bc;
} Hist_0201ba44;

typedef struct {
    Vec_0201ba44 pos;    /* 0x00 */
    Vec_0201ba44 vel;    /* 0x0c */
    Vec_0201ba44 rot;    /* 0x18 */
    Quat_0201ba44 q;     /* 0x24 */
    s32 time;            /* 0x34 */
    s32 f38;
    s32 f3c;
    s32 f40;
    Mtx33_0201ba44 m;    /* 0x44 */
} Snap_0201ba44;

typedef struct {
    Hist_0201ba44 *h;
    s32 lastT;
    s32 cnt;
    Snap_0201ba44 cur;   /* 0x0c */
    Snap_0201ba44 a;     /* 0x74 */
    Snap_0201ba44 b;     /* 0xdc */
    s32 f144;
    s32 f148;
    s32 f14c;
    s32 f150;
    u8 f154;
} Sub_0201ba44;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2c;
    s32 f30;
} UnkStruct_021049d8;

extern UnkStruct_021049d8 kNetInterpolatorTuning;
extern void *data_027e018c;
void *NetManager_GetSession(void *);
u32 NetSession_GetStartTime(void *);
void Quat_ToMtx33(Quat_0201ba44 *q, Mtx33_0201ba44 *m);
void Quat_FromMtx33(Quat_0201ba44 *q, const Mtx33_0201ba44 *m);
void Quat_Slerp(Quat_0201ba44 *a, const Quat_0201ba44 *b, const fx32 *t);
fx32 FX_Mul(fx32 a, fx32 b);
void NetInterpolator_AddSample(Sub_0201ba44 *p, s32 t, s32 z, Ent_0201ba44 *e);
void NetInterpolator_UpdateWeights(Sub_0201ba44 *p, s32 t);
void NetInterpolator_GetPosition(Vec_0201ba44 *out, Sub_0201ba44 *p, s32 t, s32 z);
void Racer_SetTransform(Racer_0201ba44 *r, State_0201ba44 *st, Mtx33_0201ba44 *m);
void Racer_ApplyNetState(Racer_0201ba44 *r, Vec_0201ba44 *a, Vec_0201ba44 *b, Mtx33_0201ba44 *m, State_0201ba44 *st, s32 d);

#pragma thumb on
void NetInterpolator_Update(Sub_0201ba44 *p)
{
    Vec_0201ba44 v;
    Mtx33_0201ba44 mtx;
    Quat_0201ba44 tmp;
    Quat_0201ba44 q;
    fx32 k;
    Ent_0201ba44 *e;
    s32 t;
    s32 d;
    int i;
    BOOL done;
    u32 now;
    float f;

    now = *(vu32 *)0x02fffc3c;
    t = now - NetSession_GetStartTime(NetManager_GetSession(data_027e018c));
    if (t == p->lastT) {
        t += p->cnt++;
    } else {
        p->cnt = 1;
        p->lastT = t;
    }
    for (i = 29; i > 0 && t < p->h->ents[i]->time; i--) {
    }
    e = p->h->ents[i];
    if (e->time < 0) {
        return;
    }
    if (p->f14c == 0) {
        p->f14c = t;
    }
    if (p->cur.time < 0) {
        p->cur.pos.x = e->st.pos.x;
        p->cur.pos.y = e->st.pos.y;
        p->cur.pos.z = e->st.pos.z;
        p->cur.vel.x = e->st.vel.x;
        p->cur.vel.y = e->st.vel.y;
        p->cur.vel.z = e->st.vel.z;
        p->cur.rot.x = e->st.rot.x;
        p->cur.rot.y = e->st.rot.y;
        p->cur.rot.z = e->st.rot.z;
        p->cur.q.x = e->st.q.x;
        p->cur.q.y = e->st.q.y;
        p->cur.q.z = e->st.q.z;
        p->cur.q.w = e->st.q.w;
        p->cur.time = e->time;
        p->cur.f38 = 0;
        p->cur.f3c = 0;
        p->cur.f40 = t;
        Quat_ToMtx33(&p->cur.q, &p->cur.m);
        p->a.pos.x = p->cur.pos.x;
        p->a.pos.y = p->cur.pos.y;
        p->a.pos.z = p->cur.pos.z;
        p->a.vel.x = p->cur.vel.x;
        p->a.vel.y = p->cur.vel.y;
        p->a.vel.z = p->cur.vel.z;
        p->a.rot.x = p->cur.rot.x;
        p->a.rot.y = p->cur.rot.y;
        p->a.rot.z = p->cur.rot.z;
        p->a.q.x = p->cur.q.x;
        p->a.q.y = p->cur.q.y;
        p->a.q.z = p->cur.q.z;
        p->a.q.w = p->cur.q.w;
        p->a.time = p->cur.time;
        p->a.f38 = p->cur.f38;
        p->a.f3c = p->cur.f3c;
        p->a.f40 = p->cur.f40;
        p->a.m = p->cur.m;
        p->b.pos.x = p->cur.pos.x;
        p->b.pos.y = p->cur.pos.y;
        p->b.pos.z = p->cur.pos.z;
        p->b.vel.x = p->cur.vel.x;
        p->b.vel.y = p->cur.vel.y;
        p->b.vel.z = p->cur.vel.z;
        p->b.rot.x = p->cur.rot.x;
        p->b.rot.y = p->cur.rot.y;
        p->b.rot.z = p->cur.rot.z;
        p->b.q.x = p->cur.q.x;
        p->b.q.y = p->cur.q.y;
        p->b.q.z = p->cur.q.z;
        p->b.q.w = p->cur.q.w;
        p->b.time = p->cur.time;
        p->b.f38 = p->cur.f38;
        p->b.f3c = p->cur.f3c;
        p->b.f40 = p->cur.f40;
        p->b.m = p->cur.m;
        p->cur.f38 = 0x800;
        p->cur.f3c = 0x800;
        p->f154 = TRUE;
    } else {
        p->f154 = FALSE;
    }
    if (e->time != p->cur.time) {
        if (++p->f148 == p->f144) {
            d = t - p->f14c;
            if (p->f144 > 0) {
                f = 0.5f + (float)(p->f144 << 12);
            } else {
                f = (float)(p->f144 << 12) - 0.5f;
            }
            p->f150 = FX_Mul(p->f150 + (s32)f / d / kNetInterpolatorTuning.f2c, kNetInterpolatorTuning.f28);
            p->f148 = 0;
            p->f14c = t;
        }
        NetInterpolator_AddSample(p, t, 0, e);
    }
    NetInterpolator_UpdateWeights(p, t);
    NetInterpolator_GetPosition(&v, p, t, 0);
    done = FALSE;
    if (kNetInterpolatorTuning.f30 != p->cur.f38 + p->a.f38) {
        Quat_FromMtx33(&q, &p->h->racer->mtx);
        tmp.x = p->cur.q.x;
        tmp.y = p->cur.q.y;
        tmp.z = p->cur.q.z;
        tmp.w = p->cur.q.w;
        k = 0x800;
        Quat_Slerp(&q, &tmp, &k);
        Quat_ToMtx33(&q, &mtx);
        done = TRUE;
    }
    if (!done) {
        mtx = p->h->racer->mtx;
    }
    if (e->st.fl.b1) {
        Racer_0201ba44 *r = p->h->racer;
        if (r->fb61 == 0) {
            if (p->h->f8bc == 0 || (!e->flag && v.y - e->st.pos.y < 0x64000)) {
                if (r->pos.y < v.y) {
                    v.y = r->pos.y;
                }
            }
        }
    }
    now = *(vu32 *)0x02fffc3c;
    d = now - NetSession_GetStartTime(NetManager_GetSession(data_027e018c)) - e->time;
    if (p->f154) {
        Racer_SetTransform(p->h->racer, &e->st, &mtx);
    }
    Racer_ApplyNetState(p->h->racer, &v, &e->st.pos, &mtx, &e->st, d);
}
#pragma thumb reset
