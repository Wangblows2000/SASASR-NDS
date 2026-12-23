#include <nitro/types.h>

typedef struct {
    u8 pad0[0xba0];
    u32 fba0;
} UnkRacer_02032088;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
    u8 pad778[0x77c - 0x778];
    s32 f77c;
    u8 pad780[0x798 - 0x780];
    u32 f798;
    u8 pad79c[0x7ac - 0x79c];
    u32 f7ac;
} UnkMgr_02032088;

typedef struct {
    u8 pad0[4];
    u8 type;
    u8 id;
    u8 data[1];
} UnkMsg_02032088;

extern void *data_027e018c;
extern UnkMgr_02032088 *gRace;
extern UnkRacer_02032088 *gRacers[];

void MI_CpuCopy8(const void *, void *, u32);
void *NetManager_GetSession(void *);
u32 NetSession_ToLocalTime(void *, u32, u32);
void NetSession_SetStartTime(void *, u32);
void NetSession_ChangeState(void *, s32);
void FriendKeyExchange_OnMessage(void *, UnkMsg_02032088 *);
void Racer_ReadFinishState(UnkRacer_02032088 *, void *);
void Racer_UpdateRacePosition(UnkRacer_02032088 *);

#pragma thumb on
void Race_OnNetMessage(void *unused, UnkMsg_02032088 *m)
{
    u8 buf[0x4c];
    u32 t5;
    u32 t6;
    switch (m->type) {
    case 5: {
        UnkMgr_02032088 *g = gRace;
        u8 id = m->id;
        MI_CpuCopy8(m->data, &t5, 4);
        t5 = NetSession_ToLocalTime(NetManager_GetSession(data_027e018c), t5, id);
        if (t5 < *(vu32 *)0x02fffc3c)
            break;
        if (g->f798 == 0 || t5 < g->f798) {
            g->f798 = t5;
            NetSession_SetStartTime(NetManager_GetSession(data_027e018c), t5);
        }
        NetSession_ChangeState(NetManager_GetSession(data_027e018c), 0xcb);
        return;
    }
    case 6: {
        UnkMgr_02032088 *g = gRace;
        u8 id = m->id;
        MI_CpuCopy8(m->data, &t6, 4);
        t6 = NetSession_ToLocalTime(NetManager_GetSession(data_027e018c), t6, id);
        if (t6 < *(vu32 *)0x02fffc3c)
            break;
        if (g->f798 == 0 || t6 < g->f798)
            g->f798 = t6;
        NetSession_ChangeState(NetManager_GetSession(data_027e018c), 0xcb);
        return;
    }
    case 8: {
        UnkMgr_02032088 *g = gRace;
        u8 id = m->id;
        UnkRacer_02032088 *r;
        s32 i;
        for (i = 0; i < g->f774; i++) {
            r = gRacers[i];
            if (id == r->fba0)
                goto found;
        }
        r = 0;
    found:
        g->f7ac |= 1 << id;
        if (r == 0)
            break;
        MI_CpuCopy8(m->data, buf, 0x4c);
        Racer_ReadFinishState(r, buf);
        if (g->f77c == 3)
            Racer_UpdateRacePosition(r);
        return;
    }
    case 4:
        FriendKeyExchange_OnMessage((u8 *)NetManager_GetSession(data_027e018c) + 0x440, m);
        break;
    }
}
#pragma thumb reset
