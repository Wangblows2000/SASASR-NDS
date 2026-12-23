#include <nitro/types.h>
#include "w79/pkt.h"

extern void *data_027e018c;
void *NetManager_GetSession(void *);
u32 NetSession_GetStartTime(void *);
BOOL Racer_IsDisconnected(Racer_w79 *r);
void NetInterpolator_Update(Sub8c0_w79 *p);
void Racer_ApplyNetState(Racer_w79 *r, Vec_w79 *a, Vec_w79 *b, Vec_w79 *c, State_w79 *st, s32 f);
void Racer_OnDisconnected(Racer_w79 *r);

#pragma thumb on
static inline u32 Lap_0201b884(Racer_w79 *r, s32 k)
{
    return r->f874 > 10 ? r->f894[k] : r->fba0;
}

void NetController_Update(Hist_w79 *o)
{
    State_w79 st;
    u32 now;

    if (o->f8b4 != 0) {
        o->f8b4--;
    }
    now = *(vu32 *)0x02fffc3c;
    if (now >= NetSession_GetStartTime(NetManager_GetSession(data_027e018c))) {
        if (Racer_IsDisconnected(o->racer)) {
            st.b0 = st.b2 = st.b3 = st.b4 = st.b5 = st.b6 = st.b7 = 0;
            st.b1 = o->racer->f120;
            st.f8 = o->racer->f938;
            st.f19 = o->racer->f878;
            st.f13 = 0x3f;
            st.f27 = 0;
            st.f21 = Lap_0201b884(o->racer, 0);
            st.f23 = Lap_0201b884(o->racer, 1);
            st.f25 = Lap_0201b884(o->racer, 2);
            st.g0 = 0;
            Racer_ApplyNetState(o->racer, &o->racer->pos, &o->racer->pos, &o->racer->f10, &st, 0);
            Racer_OnDisconnected(o->racer);
        } else {
            NetInterpolator_Update(o->f8c0);
        }
    }
}
#pragma thumb reset
