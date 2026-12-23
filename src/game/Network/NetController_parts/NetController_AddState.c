// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#include "base.h"
#include "game/Network/NetController.h"
#include "engine/Math/Quaternion.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct Quat_w79 Quat_w79;

struct Quat_w79 { fx32 x, y, z, w; };

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)
/* w79: state-history packets (NetController_AddPredictedState/0201b5f0/0201b884). C++-safe. */

/* unpacked state */

struct VObj_0201b5f0 {
    W18_V8(0) W18_V8(1) W18_V8(2)
    virtual void Send(Rec_w79 *s, Racer *r);
    virtual void Recv(Rec_w79 *s, Racer *r);
};

typedef struct {
    u8 pad0[0x60];
    VObj_0201b5f0 *f60;
    u8 pad64[0x77c - 0x64];
    u32 f77c;
} Mgr_0201b5f0_NetController_AddState;

extern "C" {
void NetController_AddState(NetController *o, const Pkt_w79 &pkt, bool replace, bool flag);
}

#pragma thumb on
static inline s32 Now_0201b5f0(void)
{
    u32 now = *(vu32 *)DSSHARED(0x02fffc3c);
    return now - NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
}

void NetController_AddState(NetController *o, const Pkt_w79 &pkt, bool replace, bool flag)
{
    RacerStateEntry *e;
    s32 i;
    Rec_w79 *s;

    /* the packet is a const reference: loads through it survive the stores to e */
    s = (Rec_w79 *)&pkt.r;
    e = 0;

    for (i = 29; i >= 0; i--) {
        RacerStateEntry *cur = o->sorted[i];
        if (s->time == cur->time) {
            if (replace) {
                e = cur;
            } else {
                goto done;
            }
        }
        if (s->time > cur->time) {
            e = o->sorted[0];
            if (i > 0) {
                MIi_CpuCopy32(&o->sorted[1], &o->sorted[0], i * sizeof(RacerStateEntry *));
            }
            o->sorted[i] = e;
        }
        if (e != 0) {
            s32 dt;
            if (s->fb.b14) {
                o->interpolator->snapshots[0].time = -1;
            }
            e->time = s->time;
            e->isPredicted = flag;
            e->state.pos = s->pos;
            e->state.velocity = s->vel;
            e->state.acceleration = s->rot;
            {
                Quat_w79 q;
                Quat_Unpack((s32 *)&q, s->q);
                (*(Quat_w79 *)&e->state.quaternion) = q;
            }
            e->state.onGround = s->fa.a29;
            e->state.drifting = s->fa.a30;
            e->state.accelerate = s->fa.a31;
            e->state.brake = s->fb.b9;
            e->state.driftCharge = s->fb.b0;
            e->state.reversing = s->fb.b10;
            e->state.fireBackwards = s->fb.b11;
            e->state.boosting = s->fb.b12;
            e->state.initialBoost = s->fb.b13;
            e->state.pickupKind = s->fa.a0;
            e->state.pickupCount = s->fa.a11;
            e->state.holdTime = s->fa.a5;
            e->state.shotAge = s->fa.a13;
            e->state.target0 = s->fa.a18;
            e->state.target1 = s->fa.a20;
            e->state.target2 = s->fa.a22;
            dt = Now_0201b5f0() - s->time;
            if (dt > 0) {
                Racer_PlayNetAnimation((s32)o->racer, (u8 *)s, dt);
                (*(Mgr_0201b5f0_NetController_AddState * *)&gRace)->f60->Recv(s, o->racer);
            }
            if ((*(Mgr_0201b5f0_NetController_AddState * *)&gRace)->f77c <= 1) {
                VEC_Distance(&s->pos, &o->racer->base.pos);
            }
            break;
        }
    }
done:
    {
        s32 first = 0;
        s32 n = 0;
        s32 j;
        for (j = 29; j >= 0; j--) {
            RacerStateEntry *c = o->sorted[j];
            if (c->time < 0) {
                return;
            }
            if (!c->isPredicted) {
                if (first == 0) {
                    first = c->time;
                } else if (++n == 4) {
                    o->packetInterval = (first - c->time) >> 2;
                    return;
                }
            }
        }
    }
}
#pragma thumb reset
