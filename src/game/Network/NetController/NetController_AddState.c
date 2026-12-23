// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#include "w18/vobj.h"
#include "w79/pkt.h"

struct VObj_0201b5f0 {
    W18_V8(0) W18_V8(1) W18_V8(2)
    virtual void Send(Rec_w79 *s, Racer_w79 *r);
    virtual void Recv(Rec_w79 *s, Racer_w79 *r);
};

typedef struct {
    u8 pad0[0x60];
    VObj_0201b5f0 *f60;
    u8 pad64[0x77c - 0x64];
    u32 f77c;
} Mgr_0201b5f0;

extern "C" {
extern Mgr_0201b5f0 *gRace;
extern void *data_027e018c;
void *NetManager_GetSession(void *);
u32 NetSession_GetStartTime(void *);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void Quat_Unpack(Quat_w79 *out, u16 *in);
void Racer_PlayNetAnimation(Racer_w79 *r, Rec_w79 *s, s32 dt);
fx32 VEC_Distance(const Vec_w79 *a, const Vec_w79 *b);
void NetController_AddState(Hist_w79 *o, const Pkt_w79 &pkt, bool replace, bool flag);
}

#pragma thumb on
static inline s32 Now_0201b5f0(void)
{
    u32 now = *(vu32 *)0x02fffc3c;
    return now - NetSession_GetStartTime(NetManager_GetSession(data_027e018c));
}

void NetController_AddState(Hist_w79 *o, const Pkt_w79 &pkt, bool replace, bool flag)
{
    Ent_w79 *e;
    s32 i;
    Rec_w79 *s;

    /* the packet is a const reference: loads through it survive the stores to e */
    s = (Rec_w79 *)&pkt.r;
    e = 0;

    for (i = 29; i >= 0; i--) {
        Ent_w79 *cur = o->ents[i];
        if (s->time == cur->time) {
            if (replace) {
                e = cur;
            } else {
                goto done;
            }
        }
        if (s->time > cur->time) {
            e = o->ents[0];
            if (i > 0) {
                MIi_CpuCopy32(&o->ents[1], &o->ents[0], i * sizeof(Ent_w79 *));
            }
            o->ents[i] = e;
        }
        if (e != 0) {
            s32 dt;
            if (s->fb.b14) {
                o->f8c0->f40 = -1;
            }
            e->time = s->time;
            e->flag = flag;
            e->st.pos = s->pos;
            e->st.vel = s->vel;
            e->st.rot = s->rot;
            {
                Quat_w79 q;
                Quat_Unpack(&q, s->q);
                e->st.q = q;
            }
            e->st.b1 = s->fa.a29;
            e->st.b0 = s->fa.a30;
            e->st.b2 = s->fa.a31;
            e->st.b3 = s->fb.b9;
            e->st.g0 = s->fb.b0;
            e->st.b4 = s->fb.b10;
            e->st.b5 = s->fb.b11;
            e->st.b6 = s->fb.b12;
            e->st.b7 = s->fb.b13;
            e->st.f8 = s->fa.a0;
            e->st.f19 = s->fa.a11;
            e->st.f13 = s->fa.a5;
            e->st.f27 = s->fa.a13;
            e->st.f21 = s->fa.a18;
            e->st.f23 = s->fa.a20;
            e->st.f25 = s->fa.a22;
            dt = Now_0201b5f0() - s->time;
            if (dt > 0) {
                Racer_PlayNetAnimation(o->racer, s, dt);
                gRace->f60->Recv(s, o->racer);
            }
            if (gRace->f77c <= 1) {
                VEC_Distance(&s->pos, &o->racer->pos);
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
            Ent_w79 *c = o->ents[j];
            if (c->time < 0) {
                return;
            }
            if (!c->flag) {
                if (first == 0) {
                    first = c->time;
                } else if (++n == 4) {
                    o->f8b8 = (first - c->time) >> 2;
                    return;
                }
            }
        }
    }
}
#pragma thumb reset
