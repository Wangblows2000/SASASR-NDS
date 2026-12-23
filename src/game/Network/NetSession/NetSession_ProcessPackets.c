#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 blk[3][0x40];
    u8 c0;
    u8 c1;
} Mem_02041920;

typedef struct {
    u32 type : 8;
    u32 aid : 4;
    u32 dst : 4;
    u32 size : 16;
} Hdr_02041920;

typedef struct {
    Hdr_02041920 hdr;
    u32 f4;
    u32 f8;
    u32 fc;
} Msg_02041920;

typedef void (*Fn_02041920)(void *obj, Msg_02041920 *msg);

typedef struct {
    void *obj;
    Fn_02041920 fn;
} Cb_02041920;

typedef struct {
    s32 hist[16];
    s32 avg;
    s32 idx;
    s32 sum;
    s32 cnt;
} Stat_02041920;

typedef struct {
    u8 pad0[4];
    u32 q;                      /* 0x004 */
    Mem_02041920 *tab[4];       /* 0x008 */
    u8 f18[0x40];
    u8 f58[0x18];               /* 0x058 */
    u8 e70[4][0x18];            /* 0x070 */
    u32 members;                /* 0x0d0 */
    u8 active;                  /* 0x0d4 */
    u8 ch;                      /* 0x0d5 */
    u8 padd6[0xdc - 0xd6];
    u8 queue[0x110 - 0xdc];     /* 0x0dc */
    Cb_02041920 cbs[4];         /* 0x110 */
    Cb_02041920 cb130;          /* 0x130 */
    Cb_02041920 cb138;          /* 0x138 */
    u8 pad140[0x148 - 0x140];
    u32 seq[4];                 /* 0x148 */
    Stat_02041920 st1[4];       /* 0x158 */
    Stat_02041920 st2[4];       /* 0x298 */
    u32 arr3d8[4];              /* 0x3d8 */
    u8 pad3e8[0x3f8 - 0x3e8];
    u32 f3f8;                   /* 0x3f8 */
    u8 f3fc[0xc];               /* 0x3fc */
} Grp_02041920;

typedef struct {
    Hdr_02041920 hdr;
    u8 data[0x18];
} Pkt1_02041920;

typedef struct {
    Hdr_02041920 hdr;
    u8 data[0xc];
} Pkt2_02041920;

extern u32 data_027e018c;

void MI_CpuFill8(void *dst, s32 c, u32 n);
void MIi_CpuClear16(u32 v, void *dst, u32 n);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u8 *NetEventQueue_New(u32 q, s32 type, s32 size);
void NetEventQueue_Push(u32 q, u8 *m);
void NetInfoRequests_ClearPlayer(u32 a, u32 idx);
void NetInfoRequests_Add(u32 a, u32 idx, s32 c);
s32 NetManager_GetLinkType(u32 a);
s32 DWC_IsValidFriendData(void *p);
void NetPacketQueue_Clear(void *q);
Msg_02041920 *NetPacketQueue_Peek(void *q);
void NetPacketQueue_Pop(void *q);
void NetSession_UpdateStatesEqual(Grp_02041920 *o);
BOOL NetInfoRequests_Has(u32 a, u32 idx, s32 c);
void NetInfoRequests_Remove(u32 a, u32 idx, s32 c);
void NetManager_SendPacket(u32 mgr, void *pkt, s32 a, s32 size);

static inline BOOL IsActive_02041920(Mem_02041920 *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->c1;
}

static inline BOOL IsMember_02041920(Grp_02041920 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return o->tab[idx]->c1;
}

static inline void Leave_02041920(Grp_02041920 *o, u8 idx)
{
    Mem_02041920 *p = o->tab[idx];
    u8 *m;
    if (IsActive_02041920(p, idx)) {
        p->c1 = 0;
        o->members &= ~(1 << idx);
        if (idx == o->ch) {
            o->active = 0;
            o->ch = 0;
            m = NetEventQueue_New(o->q, 10, 0);
        } else {
            m = NetEventQueue_New(o->q, 11, 1);
            m[0xc] = idx;
        }
        NetEventQueue_Push(o->q, m);
        NetInfoRequests_ClearPlayer(o->f3f8, idx);
    }
}

static inline void Clr_02041920(Mem_02041920 *p)
{
    u32 j;
    for (j = 0; j < 3; j++) {
        if (j != 2) {
            MI_CpuFill8(p->blk[j], 0, 0x40);
        }
    }
    p->c0 = 0;
    p->c1 = 0;
}

static inline void Join_02041920(Grp_02041920 *o, u8 idx)
{
    Mem_02041920 *p = o->tab[idx];
    u8 *m;
    Clr_02041920(p);
    p->c1 = 1;
    o->members |= 1 << idx;
    MIi_CpuClear16(0, o->e70[idx], 0x18);
    m = NetEventQueue_New(o->q, 7, 1);
    m[0xc] = idx;
    NetEventQueue_Push(o->q, m);
    NetInfoRequests_Add(o->f3f8, idx, 1);
    if (NetManager_GetLinkType(data_027e018c) == 1 || NetManager_GetLinkType(data_027e018c) == 2) {
        if (DWC_IsValidFriendData(o->f3fc)) {
            NetInfoRequests_Add(o->f3f8, idx, 2);
        }
    }
}

static inline void Stat_02041920_upd(Stat_02041920 *s)
{
    if (s->cnt < 16)
        s->avg = s->sum / ++s->cnt;
    else
        s->avg = s->sum / 16;
}

#define MIN_(a, b) ((a) <= (b) ? (a) : (b))

void NetSession_ProcessPackets(Grp_02041920 *o)
{
    Pkt1_02041920 pkt1;
    Pkt2_02041920 pkt2;
    u8 buf[0xc];
    u32 flags;
    Msg_02041920 *msg;

    if (o->active == 0) {
        NetPacketQueue_Clear(o->queue);
        return;
    }
    while ((msg = NetPacketQueue_Peek(o->queue)) != NULL) {
        switch (msg->hdr.type) {
        case 0x38: {
            u32 size = msg->hdr.size - 4;
            Mem_02041920 *p = o->tab[msg->hdr.aid];
            Cb_02041920 *cb;
            MI_CpuCopy8(&msg->f4, p->blk[1 - p->c0], MIN_(size, 0x40));
            MI_CpuCopy8(&msg->f4, p->blk[2], MIN_(size, 0x40));
            p->c0 = 1 - p->c0;
            cb = &o->cbs[msg->hdr.aid];
            if (cb->fn != NULL)
                cb->fn(cb->obj, msg);
            break;
        }
        case 0x39: {
            u32 i;
            for (i = 0; i < 4; i++) {
                if (i == o->ch)
                    continue;
                if (IsMember_02041920(o, i)) {
                    if (!(*(u16 *)&msg->f4 & (1 << i)))
                        Leave_02041920(o, i);
                } else {
                    if (*(u16 *)&msg->f4 & (1 << i))
                        Join_02041920(o, i);
                }
            }
            break;
        }
        case 0x37:
            if (o->cb130.fn != NULL)
                o->cb130.fn(o->cb130.obj, msg);
            break;
        case 0x3b: {
            u32 aid = msg->hdr.aid;
            if (msg->f4 == o->seq[aid]) {
                u32 now = *(vu32 *)0x02fffc3c; s32 rtt = now - msg->f8;
                s32 ofs = msg->fc - ((rtt + 1) >> 1) - msg->f8;
                Stat_02041920 *s1 = &o->st1[aid];
                Stat_02041920 *s2 = &o->st2[aid];
                s1->sum -= s1->hist[s1->idx];
                s2->sum -= s2->hist[s2->idx];
                s1->hist[s1->idx] = ofs;
                s2->hist[s2->idx] = rtt;
                s1->sum += ofs;
                s2->sum += rtt;
                if (++s1->idx == 16)
                    s1->idx = 0;
                if (++s2->idx == 16)
                    s2->idx = 0;
                Stat_02041920_upd(s1);
                Stat_02041920_upd(s2);
            }
            break;
        }
        case 0x3c:
            o->arr3d8[msg->hdr.aid] = msg->f4;
            NetSession_UpdateStatesEqual(o);
            if (o->cb138.fn != NULL)
                o->cb138.fn(o->cb138.obj, msg);
            break;
        case 0x3d:
            if (NetInfoRequests_Has(o->f3f8, msg->hdr.aid, 1)) {
                u16 *s;
                NetInfoRequests_Remove(o->f3f8, msg->hdr.aid, 1);
                MIi_CpuCopy16(&msg->f4, o->e70[msg->hdr.aid], 0x18);
                s = (u16 *)&msg->f4;
                while (*s != 0)
                    s++;
            }
            break;
        case 0x3e:
            if (NetInfoRequests_Has(o->f3f8, msg->hdr.aid, 2)) {
                u32 q;
                NetInfoRequests_Remove(o->f3f8, msg->hdr.aid, 2);
                q = o->q;
                MI_CpuCopy8(&msg->f4, buf, 0xc);
                if (DWC_IsValidFriendData(buf)) {
                    u8 *m = NetEventQueue_New(q, 8, 0xd);
                    m[0xc] = msg->hdr.aid;
                    MI_CpuCopy8(&msg->f4, m + 0xd, 0xc);
                    NetEventQueue_Push(q, m);
                }
            }
            break;
        case 0x3f:
            flags = msg->f4;
            if (flags & 1) {
                flags &= ~1;
                pkt1.hdr.type = 0x3d;
                pkt1.hdr.size = 0x1c;
                pkt1.hdr.aid = o->ch;
                pkt1.hdr.dst = 1 << msg->hdr.aid;
                MIi_CpuCopy16(o->f58, pkt1.data, 0x18);
                NetManager_SendPacket(data_027e018c, &pkt1, 0, 0x28);
            }
            if (flags & 2) {
                flags &= ~2;
                pkt2.hdr.type = 0x3e;
                pkt2.hdr.size = 0x10;
                pkt2.hdr.aid = o->ch;
                pkt2.hdr.dst = 1 << msg->hdr.aid;
                MI_CpuCopy8(o->f3fc, pkt2.data, 0xc);
                NetManager_SendPacket(data_027e018c, &pkt2, 0, 0x28);
            }
            if (flags != 0) {
                u8 *m = NetEventQueue_New(o->q, 9, 5);
                m[0xc] = msg->hdr.aid;
                MI_CpuCopy8(&flags, m + 0xd, 4);
                NetEventQueue_Push(o->q, m);
            }
            break;
        }
        NetPacketQueue_Pop(o->queue);
    }
}

#pragma thumb reset
