// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/NetController.h"
#include "engine/Math/Quaternion.h"
#include "engine/types.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Bits_0201ba44 Bits_0201ba44;
typedef struct Data_0201be88 Data_0201be88;
typedef struct Mtx33_0201ba44 Mtx33_0201ba44;
typedef struct Mtx_0201be88 Mtx_0201be88;
typedef struct Quat_0201ba44 Quat_0201ba44;
typedef struct State_0201ba44 State_0201ba44;
typedef struct UnkStruct_0202c5c4_Racer_OnDisconnected UnkStruct_0202c5c4_Racer_OnDisconnected;
typedef struct UnkStruct_021049d8_NetInterpolator_Update UnkStruct_021049d8_NetInterpolator_Update;
typedef struct UnkStruct_021049d8_NetInterpolator_UpdateWeights UnkStruct_021049d8_NetInterpolator_UpdateWeights;

struct Mtx_0201be88 {
    fx32 m[9];
};

struct Data_0201be88 {
    u8 pad0[4];
    fx32 f4;
    u8 pad8[0xc - 8];
    fx32 fc;
    fx32 f10;
    u8 pad14[0x18 - 0x14];
    fx32 f18;
};

struct Quat_0201ba44 { fx32 x, y, z, w; };

struct Mtx33_0201ba44 { fx32 m[9]; };

struct Bits_0201ba44 {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 rest : 30;
};

struct State_0201ba44 {
    VecFx32 pos;   /* 0x00 */
    VecFx32 vel;   /* 0x0c */
    VecFx32 rot;   /* 0x18 */
    Quat_0201ba44 q;    /* 0x24 */
    Bits_0201ba44 fl;   /* 0x34 */
    u32 f38;
};

struct UnkStruct_021049d8_NetInterpolator_Update {
    u8 pad0[0x28];
    s32 f28;
    s32 f2c;
    s32 f30;
};

struct UnkStruct_021049d8_NetInterpolator_UpdateWeights { u8 pad0[0x1c]; s32 min114; s32 maxac; s32 max44; };

#pragma thumb on

void GameMode_ReadRacerState(void) {
}

#pragma thumb reset

/* w79: state-history packets (NetController_AddPredictedState/0201b5f0/0201b884). C++-safe. */

/* wire record (packet body) */

/* unpacked state */

#pragma thumb on
static inline u32 Lap_0201b884(Racer *r, s32 k)
{
    return r->fireDelay > 10 ? r->netTargets[k] : r->netPlayer;
}

void NetController_Update(NetController *o)
{
    RacerState st;
    u32 now;

    if (o->predictTimer != 0) {
        o->predictTimer--;
    }
    now = *(vu32 *)DSSHARED(0x02fffc3c);
    if (now >= NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)))) {
        if (Racer_IsDisconnected((s32)o->racer)) {
            st.drifting = st.accelerate = st.brake = st.reversing = st.fireBackwards = st.boosting = st.initialBoost = 0;
            st.onGround = o->racer->base.onGround;
            st.pickupKind = o->racer->heldPickup;
            st.pickupCount = o->racer->pickupCount;
            st.holdTime = 0x3f;
            st.shotAge = 0;
            st.target0 = Lap_0201b884(o->racer, 0);
            st.target1 = Lap_0201b884(o->racer, 1);
            st.target2 = Lap_0201b884(o->racer, 2);
            st.driftCharge = 0;
            Racer_ApplyNetState(o->racer, &o->racer->base.pos, &o->racer->base.pos, (Mtx_0202c660 *)&o->racer->base.rot, (State_0202c660 *)&st, 0);
            Racer_OnDisconnected((UnkStruct_0202c5c4_Racer_OnDisconnected *)o->racer);
        } else {
            NetInterpolator_Update((Sub_0201ba44 *)o->interpolator);
        }
    }
}

void NetInterpolator_Update(Sub_0201ba44 *p)
{
    VecFx32 v;
    Mtx33_0201ba44 mtx;
    Quat_0201ba44 tmp;
    Quat_0201ba44 q;
    fx32 k;
    RacerStateEntry *e;
    s32 t;
    s32 d;
    int i;
    BOOL done;
    u32 now;
    float f;

    now = *(vu32 *)DSSHARED(0x02fffc3c);
    t = now - NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    if (t == p->lastT) {
        t += p->cnt++;
    } else {
        p->cnt = 1;
        p->lastT = t;
    }
    for (i = 29; i > 0 && t < p->h->sorted[i]->time; i--) {
    }
    e = p->h->sorted[i];
    if (e->time < 0) {
        return;
    }
    if (p->f14c == 0) {
        p->f14c = t;
    }
    if (p->cur.time < 0) {
        p->cur.pos.x = (*(State_0201ba44 *)&e->state).pos.x;
        p->cur.pos.y = (*(State_0201ba44 *)&e->state).pos.y;
        p->cur.pos.z = (*(State_0201ba44 *)&e->state).pos.z;
        p->cur.velocity.x = (*(State_0201ba44 *)&e->state).vel.x;
        p->cur.velocity.y = (*(State_0201ba44 *)&e->state).vel.y;
        p->cur.velocity.z = (*(State_0201ba44 *)&e->state).vel.z;
        p->cur.acceleration.x = (*(State_0201ba44 *)&e->state).rot.x;
        p->cur.acceleration.y = (*(State_0201ba44 *)&e->state).rot.y;
        p->cur.acceleration.z = (*(State_0201ba44 *)&e->state).rot.z;
        (*(Quat_0201ba44 *)&p->cur.quaternion).x = (*(State_0201ba44 *)&e->state).q.x;
        (*(Quat_0201ba44 *)&p->cur.quaternion).y = (*(State_0201ba44 *)&e->state).q.y;
        (*(Quat_0201ba44 *)&p->cur.quaternion).z = (*(State_0201ba44 *)&e->state).q.z;
        (*(Quat_0201ba44 *)&p->cur.quaternion).w = (*(State_0201ba44 *)&e->state).q.w;
        p->cur.time = e->time;
        p->cur.weight = 0;
        p->cur.startWeight = 0;
        p->cur.startTime = t;
        Quat_ToMtx33((const Quat *)&(*(Quat_0201ba44 *)&p->cur.quaternion), (fx32 *)&(*(Mtx33_0201ba44 *)&p->cur.rotation));
        p->a.pos.x = p->cur.pos.x;
        p->a.pos.y = p->cur.pos.y;
        p->a.pos.z = p->cur.pos.z;
        p->a.velocity.x = p->cur.velocity.x;
        p->a.velocity.y = p->cur.velocity.y;
        p->a.velocity.z = p->cur.velocity.z;
        p->a.acceleration.x = p->cur.acceleration.x;
        p->a.acceleration.y = p->cur.acceleration.y;
        p->a.acceleration.z = p->cur.acceleration.z;
        (*(Quat_0201ba44 *)&p->a.quaternion).x = (*(Quat_0201ba44 *)&p->cur.quaternion).x;
        (*(Quat_0201ba44 *)&p->a.quaternion).y = (*(Quat_0201ba44 *)&p->cur.quaternion).y;
        (*(Quat_0201ba44 *)&p->a.quaternion).z = (*(Quat_0201ba44 *)&p->cur.quaternion).z;
        (*(Quat_0201ba44 *)&p->a.quaternion).w = (*(Quat_0201ba44 *)&p->cur.quaternion).w;
        p->a.time = p->cur.time;
        p->a.weight = p->cur.weight;
        p->a.startWeight = p->cur.startWeight;
        p->a.startTime = p->cur.startTime;
        (*(Mtx33_0201ba44 *)&p->a.rotation) = (*(Mtx33_0201ba44 *)&p->cur.rotation);
        p->b.pos.x = p->cur.pos.x;
        p->b.pos.y = p->cur.pos.y;
        p->b.pos.z = p->cur.pos.z;
        p->b.velocity.x = p->cur.velocity.x;
        p->b.velocity.y = p->cur.velocity.y;
        p->b.velocity.z = p->cur.velocity.z;
        p->b.acceleration.x = p->cur.acceleration.x;
        p->b.acceleration.y = p->cur.acceleration.y;
        p->b.acceleration.z = p->cur.acceleration.z;
        (*(Quat_0201ba44 *)&p->b.quaternion).x = (*(Quat_0201ba44 *)&p->cur.quaternion).x;
        (*(Quat_0201ba44 *)&p->b.quaternion).y = (*(Quat_0201ba44 *)&p->cur.quaternion).y;
        (*(Quat_0201ba44 *)&p->b.quaternion).z = (*(Quat_0201ba44 *)&p->cur.quaternion).z;
        (*(Quat_0201ba44 *)&p->b.quaternion).w = (*(Quat_0201ba44 *)&p->cur.quaternion).w;
        p->b.time = p->cur.time;
        p->b.weight = p->cur.weight;
        p->b.startWeight = p->cur.startWeight;
        p->b.startTime = p->cur.startTime;
        (*(Mtx33_0201ba44 *)&p->b.rotation) = (*(Mtx33_0201ba44 *)&p->cur.rotation);
        p->cur.weight = 0x800;
        p->cur.startWeight = 0x800;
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
            p->f150 = FX_Mul(p->f150 + (s32)f / d / (*(UnkStruct_021049d8_NetInterpolator_Update *)&kNetInterpolatorTuning).f2c, (*(UnkStruct_021049d8_NetInterpolator_Update *)&kNetInterpolatorTuning).f28);
            p->f148 = 0;
            p->f14c = t;
        }
        NetInterpolator_AddSample((Obj_0201be88_NetInterpolator_AddSample *)p, t, 0, (const Src_0201be88_NetInterpolator_AddSample *)e);
    }
    NetInterpolator_UpdateWeights((NetInterpolator *)p, t);
    NetInterpolator_GetPosition((Vec_0201c668 *)&v, (Ent_0201c668_NetInterpolator_GetPosition *)p, t, 0);
    done = FALSE;
    if ((*(UnkStruct_021049d8_NetInterpolator_Update *)&kNetInterpolatorTuning).f30 != p->cur.weight + p->a.weight) {
        Quat_FromMtx33((Quat *)&q, (const Mtx33_020378cc *)&(*(Mtx33_0201ba44 *)&p->h->racer->base.rot));
        tmp.x = (*(Quat_0201ba44 *)&p->cur.quaternion).x;
        tmp.y = (*(Quat_0201ba44 *)&p->cur.quaternion).y;
        tmp.z = (*(Quat_0201ba44 *)&p->cur.quaternion).z;
        tmp.w = (*(Quat_0201ba44 *)&p->cur.quaternion).w;
        k = 0x800;
        Quat_Slerp((Quat *)&q, (const Quat *)&tmp, &k);
        Quat_ToMtx33((const Quat *)&q, (fx32 *)&mtx);
        done = TRUE;
    }
    if (!done) {
        mtx = (*(Mtx33_0201ba44 *)&p->h->racer->base.rot);
    }
    if ((*(State_0201ba44 *)&e->state).fl.b1) {
        Racer *r = p->h->racer;
        if (r->useSurfaceGravity == 0) {
            if (p->h->unk_8bc == 0 || (!e->isPredicted && v.y - (*(State_0201ba44 *)&e->state).pos.y < 0x64000)) {
                if (r->base.pos.y < v.y) {
                    v.y = r->base.pos.y;
                }
            }
        }
    }
    now = *(vu32 *)DSSHARED(0x02fffc3c);
    d = now - NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) - e->time;
    if (p->f154) {
        Racer_SetTransform(p->h->racer, (VecFx32 *)&(*(State_0201ba44 *)&e->state), (Mtx_0202c9cc *)&mtx);
    }
    Racer_ApplyNetState(p->h->racer, &v, &(*(State_0201ba44 *)&e->state).pos, (Mtx_0202c660 *)&mtx, (State_0202c660 *)&(*(State_0201ba44 *)&e->state), d);
}

void NetInterpolator_UpdateWeights(NetInterpolator *p, int n) {
    s32 v;
    float f;
    if (n > 0) {
        f = 0.5f + (float)(n << 12);
    } else {
        f = (float)(n << 12) - 0.5f;
    }
    v = p->snapshots[0].startWeight + (n - p->snapshots[0].startTime) * p->weightRate;
    if (v > (*(UnkStruct_021049d8_NetInterpolator_UpdateWeights *)&kNetInterpolatorTuning).max44) v = 0x800;
    if (v > p->snapshots[0].weight) p->snapshots[0].weight = v;
    v = p->snapshots[1].startWeight + (n - p->snapshots[1].startTime) * p->weightRate;
    if (v > (*(UnkStruct_021049d8_NetInterpolator_UpdateWeights *)&kNetInterpolatorTuning).maxac) v = 0x800;
    if (v > p->snapshots[1].weight) p->snapshots[1].weight = v;
    v = p->snapshots[2].startWeight - ((n - p->snapshots[2].startTime) * 2) * p->weightRate;
    if (v < (*(UnkStruct_021049d8_NetInterpolator_UpdateWeights *)&kNetInterpolatorTuning).min114) v = 0;
    p->snapshots[2].weight = v;
}
#pragma thumb reset

#pragma optimization_level 3
static inline fx32 FxMul_0201be88(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201be88 {
    fx32 x, y, z;
    Vec_0201be88() {}
    Vec_0201be88(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0201be88 &operator=(const Vec_0201be88 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_0201be88 operator*(fx32 s) const
    {
        return Vec_0201be88(FxMul_0201be88(x, s), FxMul_0201be88(y, s), FxMul_0201be88(z, s));
    }
    Vec_0201be88 operator+(const Vec_0201be88 &o) const
    {
        return Vec_0201be88(x + o.x, y + o.y, z + o.z);
    }
};

struct Quat_0201be88 {
    fx32 x, y, z, w;
    Quat_0201be88 &operator=(const Quat_0201be88 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

struct Key_0201be88_NetInterpolator_AddSample {
    Vec_0201be88 pos;
    Vec_0201be88 v0c;
    Vec_0201be88 v18;
    Quat_0201be88 q;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    Mtx_0201be88 m;
};

struct Src_0201be88_NetInterpolator_AddSample {
    s32 f0;
    s32 f4;
    Vec_0201be88 pos;
    Vec_0201be88 v0c;
    Vec_0201be88 v18;
    Quat_0201be88 q;
};

struct Obj_0201be88_NetInterpolator_AddSample {
    u8 pad0[0xc];
    Key_0201be88_NetInterpolator_AddSample cur;
    Key_0201be88_NetInterpolator_AddSample prev;
    Vec_0201be88 fdc;
    Vec_0201be88 fe8;
    Vec_0201be88 ff4;
    Quat_0201be88 q100;
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11c;
    Mtx_0201be88 m120;
    u8 pad144[0x150 - 0x144];
    s32 f150;
};

#pragma thumb on

static inline void Scale_0201be88(s32 *out, const Vec_0201be88 *v, fx32 s)
{
    fx32 z = FxMul_0201be88(v->z, s);
    fx32 y = FxMul_0201be88(v->y, s);
    fx32 x = FxMul_0201be88(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201be88(s32 *out, const Vec_0201be88 *a, const Vec_0201be88 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void NetInterpolator_AddSample(Obj_0201be88_NetInterpolator_AddSample *o, s32 time, u8 ext, const Src_0201be88_NetInterpolator_AddSample *src)
{
    Vec_0201be88 a;
    Vec_0201be88 b;
    Vec_0201be88 p;
    Vec_0201be88 q;
    Vec_0201be88 e;
    Vec_0201be88 h;
    Vec_0201be88 e2;
    Vec_0201be88 e1;
    Vec_0201be88 h2;
    Vec_0201be88 h1;
    Vec_0201be88 r3;
    Vec_0201be88 r2;
    Vec_0201be88 r1;
    Vec_0201be88 s3;
    Vec_0201be88 s2;
    Vec_0201be88 s1;
    Vec_0201be88 t3;
    Vec_0201be88 t2;
    Vec_0201be88 t1;
    fx32 s;
    fx32 d1;
    fx32 d0;
    fx32 t;
    fx32 sum;

    t = o->f114;
    sum = o->prev.f38 + t;
    if ((*(Data_0201be88 *)&kNetInterpolatorTuning).f18 != sum)
        t = ((fx32 (*)(fx32, fx32))FX_Div)(t, sum);
    s = 0x1000 - t;
    d0 = (time - o->prev.f34) << 12;
    d1 = (time - o->f110) << 12;
    Scale_0201be88((s32 *)&a, &o->prev.v0c, d0);
    Scale_0201be88((s32 *)&b, &o->fe8, d1);
    Add_0201be88((s32 *)&p, &o->prev.pos, &a);
    Add_0201be88((s32 *)&q, &o->fdc, &b);
    if (ext) {
        Scale_0201be88((s32 *)&e1, &o->prev.v18, d0);
        Scale_0201be88((s32 *)&e2, &e1, d0);
        Scale_0201be88((s32 *)&e, &e2, (*(Data_0201be88 *)&kNetInterpolatorTuning).f4);
        Scale_0201be88((s32 *)&h1, &o->ff4, d1);
        Scale_0201be88((s32 *)&h2, &h1, d1);
        Scale_0201be88((s32 *)&h, &h2, (*(Data_0201be88 *)&kNetInterpolatorTuning).f10);
        if (VEC_DotProduct((const VecFx32 *)&a, (const VecFx32 *)&e) >= 0) {
            p.x += e.x;
            p.y += e.y;
            p.z += e.z;
        }
        if (VEC_DotProduct((const VecFx32 *)&b, (const VecFx32 *)&h) >= 0) {
            q.x += h.x;
            q.y += h.y;
            q.z += h.z;
        }
    }
    Scale_0201be88((s32 *)&r1, &q, t);
    Scale_0201be88((s32 *)&r2, &p, s);
    Add_0201be88((s32 *)&r3, &r2, &r1);
    o->fdc = r3;
    Scale_0201be88((s32 *)&s1, &o->fe8, t);
    Scale_0201be88((s32 *)&s2, &o->prev.v0c, s);
    Add_0201be88((s32 *)&s3, &s2, &s1);
    o->fe8 = s3;
    Scale_0201be88((s32 *)&t1, &o->ff4, t);
    Scale_0201be88((s32 *)&t2, &o->prev.v18, s);
    Add_0201be88((s32 *)&t3, &t2, &t1);
    o->ff4 = t3;
    {
        s32 tt = s;
        Quat_Slerp((Quat *)&o->q100, (const Quat *)&o->prev.q, &tt);
    }
    Quat_ToMtx33((const Quat *)&o->q100, (fx32 *)&o->m120);
    o->f114 += o->prev.f38;
    if (o->f114 > (*(Data_0201be88 *)&kNetInterpolatorTuning).fc)
        o->f114 = 0x1000;
    o->f110 = time;
    o->f11c = time;
    o->f118 = o->f114;
    o->prev = o->cur;
    o->cur.pos = src->pos;
    o->cur.v0c = src->v0c;
    o->cur.v18 = src->v18;
    o->cur.q = src->q;
    o->cur.f34 = src->f0;
    o->cur.f38 = 0;
    o->cur.f40 = time;
    o->cur.f3c = o->f150;
    Quat_ToMtx33((const Quat *)&o->cur.q, (fx32 *)&o->cur.m);
}

#pragma thumb reset

static inline fx32 FxMul_0201c668(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201c668 {
    fx32 x, y, z;
    Vec_0201c668() {}
    Vec_0201c668 &operator=(const Vec_0201c668 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_0201c668 &operator+=(const Vec_0201c668 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Ent_0201c668_NetInterpolator_GetPosition {
    u8 pad0[0xc];
    Vec_0201c668 pos; /* 0x0c */
    Vec_0201c668 vel; /* 0x18 */
    Vec_0201c668 acc; /* 0x24 */
    u8 pad30[0x40 - 0x30];
    s32 time;         /* 0x40 */
    fx32 weight;      /* 0x44 */
    u8 pad48[0x68 - 0x48];
};

#pragma thumb on

static inline void Scale_0201c668(s32 *out, const Vec_0201c668 *v, fx32 s)
{
    fx32 z = FxMul_0201c668(v->z, s);
    fx32 y = FxMul_0201c668(v->y, s);
    fx32 x = FxMul_0201c668(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201c668(s32 *out, const Vec_0201c668 *a, const Vec_0201c668 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* Weighted sum of three extrapolated positions, normalised by the total weight. */
void NetInterpolator_GetPosition(Vec_0201c668 *out, Ent_0201c668_NetInterpolator_GetPosition *tab, s32 t, BOOL useAcc)
{
    fx32 dt;
    fx32 sum;
    for (u32 k = 0; k < 3; k++) {
        const Ent_0201c668_NetInterpolator_GetPosition *e = &tab[k];
        dt = (t - e->time) << 12;
        Vec_0201c668 a;
        Vec_0201c668 b;
        Scale_0201c668((s32 *)&a, &e->vel, dt);
        Add_0201c668((s32 *)&b, &e->pos, &a);
        if (useAcc) {
            Vec_0201c668 ve;
            Vec_0201c668 vd;
            Vec_0201c668 vc;
            Scale_0201c668((s32 *)&vc, &e->acc, dt);
            Scale_0201c668((s32 *)&vd, &vc, dt);
            Scale_0201c668((s32 *)&ve, &vd, kNetInterpolatorTuning.f8);
            if (VEC_DotProduct((const VecFx32 *)&a, (const VecFx32 *)&ve) >= 0) {
                b += ve;
            }
        }
        {
            Vec_0201c668 f;
            Scale_0201c668((s32 *)&f, &b, e->weight);
            b = f;
        }
        if (k == 0) {
            *out = b;
        } else {
            *out += b;
        }
    }
    sum = tab[0].weight;
    sum += tab[1].weight;
    sum += tab[2].weight;
    if (kNetInterpolatorTuning.f14 != sum && kNetInterpolatorTuning.f0 != sum) {
        out->x = ((fx32 (*)(fx32, fx32))FX_Div)(out->x, sum);
        out->y = ((fx32 (*)(fx32, fx32))FX_Div)(out->y, sum);
        out->z = ((fx32 (*)(fx32, fx32))FX_Div)(out->z, sum);
    }
}

#pragma thumb reset
#pragma optimization_level reset

