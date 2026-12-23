// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/WfcLink.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetSession.h"
#include "libs/DWC/base/dwc_base64.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/ranking/dwc_ranking.h"
#include "libs/DWC/transport/dwc_transport.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct UnkG_02044a20 UnkG_02044a20;
typedef struct UnkG_02044b04 UnkG_02044b04;
typedef struct UnkG_02044b30 UnkG_02044b30;
typedef struct UnkInfo_02044bec UnkInfo_02044bec;
typedef struct UnkStruct_02044bec_cb UnkStruct_02044bec_cb;
typedef struct UnkStruct_02044bec_owner UnkStruct_02044bec_owner;
typedef struct UnkStruct_02044bec_vt UnkStruct_02044bec_vt;
typedef struct UnkStruct_02117838 UnkStruct_02117838;

struct UnkStruct_02044bec_vt {
    void *f0[7];
    void (*notify)(UnkStruct_02044bec_cb *self, u32 aid, void *info);
};

struct UnkStruct_02044bec_cb {
    UnkStruct_02044bec_vt *vt;
};

struct UnkStruct_02044bec_owner {
    u8 pad0[0x28];
    UnkStruct_02044bec_cb *cb;
};

struct UnkInfo_02044bec {
    u8 pad0[0x18];
    u16 f18;
    u8 pad1a[0x80 - 0x1a];
};

struct UnkG_02044a20 {
    u32 f0;
    void *f4;
};

struct UnkG_02044b04 {
    u32 f0;
    void *f4;
};

struct UnkG_02044b30 {
    u32 f0;
    void *f4;
};

struct UnkStruct_02117838 {
    u8 pad0[4];
    WfcLink *wl;
};

#pragma thumb on

s32 WfcLink_OnAnybodyMatchConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return ((s32 (*)(void *, u32, u32, u32, u32, u32, u32))WfcLink_HandleAnybodyMatchConnected)((*(UnkG_02044a20 *)&sWfcLinkState).f4, a, b, c, d, e, f);
}

s32 WfcLink_EvaluateAnybodyMatch(const char *s)
{
    s32 r;
    if (DWC_GetMatchIntValue((s32)s, (s32)((char *)&data_021081ec), -1) < 0) {
        return 0;
    }
    r = DWC_GetMatchIntValue((s32)s, (s32)((char *)&data_021081c4), -1);
    if (r < 0) {
        return 0;
    }
    if (r != 0) {
        return 0;
    }
    return 1000;
}

void WfcLink_StartHosting(WfcLink *o, u8 *p)
{
    o->matchMode = 4;
    o->base.state = 6;
    if (DWC_SetupGameServer(2, *p, (u32)WfcLink_OnHostConnected, 0, (u32)WfcLink_OnNewClient, 0, (u32)WfcLink_OnConnectionAttempt, 0, 0) == 0) {
        o->base.state = 4;
        if (WfcLink_PollError((UnkStruct_02044088 *)o)) {
            WfcLink_HandleError(o);
        }
        o->unk_31b0 = 1;
    } else {
        o->unk_31b0 = 0;
        if (WfcLink_PollError((UnkStruct_02044088 *)o)) {
            WfcLink_HandleError(o);
        }
    }
}

s32 WfcLink_OnHostConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return ((s32 (*)(void *, u32, u32, u32, u32, u32, u32))WfcLink_HandleHostConnected)((*(UnkG_02044b04 *)&sWfcLinkState).f4, a, b, c, d, e, f);
}

s32 WfcLink_OnJoinConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return ((s32 (*)(void *, u32, u32, u32, u32, u32, u32))WfcLink_HandleJoinConnected)((*(UnkG_02044b30 *)&sWfcLinkState).f4, a, b, c, d, e, f);
}

void WfcLink_OnServersUpdated(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4);
    if ((s32)p1 != 0) {
        *(u8 *)((u8 *)t0 + 0x31b2) = 1;
    }
    *(u8 *)((u8 *)t0 + 0x31ad) = 1;
}

void WfcLink_OnFriendStatus(s32 p0, s32 p1, s32 p2, s32 p3) {
    ((s32 (*)(...))WfcLink_HandleFriendStatus)(*(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4), p0, p1, p2, p3);
}

struct UnkObj_02044ba4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(u32 idx, u32 arg);
};

struct UnkSub_02044ba4_WfcLink_OnFriendDeleted {
    u8 pad[0x28];
    UnkObj_02044ba4 *f28;
};

struct UnkStruct_02044ba4_WfcLink_OnFriendDeleted {
    u8 pad0[0x31b2];
    u8 f31b2;
    u8 pad31b3[0x327c - 0x31b3];
    u8 *buf;
    u32 stride;
    u8 pad3284[0x3370 - 0x3284];
    UnkSub_02044ba4_WfcLink_OnFriendDeleted *f3370;
};

struct UnkG_02044ba4_WfcLink_OnFriendDeleted {
    u32 f0;
    UnkStruct_02044ba4_WfcLink_OnFriendDeleted *f4;
};

extern "C" {

void WfcLink_OnFriendDeleted(u32 idx, u32 arg)
{
    UnkStruct_02044ba4_WfcLink_OnFriendDeleted *o = (*(UnkG_02044ba4_WfcLink_OnFriendDeleted *)&sWfcLinkState).f4;
    if (o->f3370 != 0) {
        o->f3370->f28->v6(idx, arg);
    }
    MI_CpuFill8(o->buf + idx * o->stride, 0, o->stride);
    o->f31b2 = 1;
}

}

void WfcLink_OnSuspendMatch(void) {
}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

static inline void Go(WfcLink *p, s32 *st) {
    u32 r = (u32)NetLink_NewMessage((u8 *)p, *st);
    *st -= 12;
    NetLink_PostMessage((NetLink *)p, (void *)r, *st);
}

void WfcLink_HandleFriendStatus(WfcLink *p, u32 aid, u32 kind, const char *str) {
    UnkInfo_02044bec info;
    switch (kind) {
    case 0:
        if (p->matchMode == 5 && (NetLink_GetState((u8 *)p) == 7 || NetLink_GetState((u8 *)p) == 4) && aid == p->hostFriendIndex) {
            s32 st = 11;
            Go(p, &st);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    if (kind != 0 && str[0] != 0) {
        if (DWC_Base64Decode(str, STD_GetStringLength(str), (u8 *)&info, 0x80) > 0) {
            p->friendStatus[aid] = info.f18;
            if (p->friendKeys) {
                UnkStruct_02044bec_cb *cb = ((UnkStruct_02044bec_owner *)p->friendKeys)->cb;
                cb->vt->notify(cb, aid, &info);
            }
        }
    } else {
        if (p->friendKeys) {
            UnkStruct_02044bec_cb *cb = ((UnkStruct_02044bec_owner *)p->friendKeys)->cb;
            cb->vt->notify(cb, aid, 0);
            p->friendStatus[aid] = 0;
        }
    }
}

void WfcLink_HandleFriendMatchConnected(UnkStruct_02044ccc *o, s32 ev, s32 a, s32 b, s32 c)
{
    u32 old, cur, diff, i;
    if (ev == 10) {
        WfcLink_PollError((UnkStruct_02044088 *)o);
        return;
    }
    if (ev == 0) {
        if (a != 0) {
            if (b != 0 || c != 0) {
                o->state = 4;
            }
            return;
        }
        WfcLink_AddPeer((WfcLink *)o, DWC_GetMyAID());
        old = NetSession_GetPlayerMask((s32)o->f4);
        cur = DWC_GetAIDBitmap();
        diff = cur & (old ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & diff) {
                WfcLink_AddPeer((WfcLink *)o, i);
            }
        }
        o->state = 7;
        o->f3330 = NetSession_GetLocalPlayer((s32)o->f4) + 1;
        if (o->f3330 == 4) {
            o->f3330 = 0;
        }
        *(u32 *)(o->f4 + 0xd8) = DWC_GetGroupID();
    } else {
        WfcLink_PollError((UnkStruct_02044088 *)o);
    }
}

void WfcLink_HandleAnybodyMatchConnected(WfcLink *o, s32 ev, s32 a, s32 b, s32 c)
{
    u32 old, cur, diff, i;
    if (ev == 0) {
        if (a != 0) {
            if (b != 0 || c != 0) {
                o->base.state = 4;
            }
            return;
        }
        WfcLink_AddPeer(o, DWC_GetMyAID());
        old = NetSession_GetPlayerMask((s32)o->base.session);
        cur = DWC_GetAIDBitmap();
        diff = cur & (old ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & diff) {
                WfcLink_AddPeer(o, i);
            }
        }
        o->base.state = 7;
        o->unk_3330 = NetSession_GetLocalPlayer((s32)o->base.session) + 1;
        if (o->unk_3330 == 4) {
            o->unk_3330 = 0;
        }
    } else {
        WfcLink_PollError((UnkStruct_02044088 *)o);
    }
}

void WfcLink_PingNextPeer(UnkStruct_02044dd8 *o) {
    u32 mask;
    u32 i;
    u32 cur;
    if (++o->timer >= 0x5a) {
        o->timer = 0;
        i = 0;
        mask = NetSession_GetPlayerMask(o->h);
        mask &= ~(1 << NetSession_GetLocalPlayer(o->h));
        if (mask != 0) {
            do {
                if (++o->idx >= 4) {
                    o->idx = 0;
                }
                cur = o->idx;
                if ((1 << cur) & mask) {
                    break;
                }
                i++;
            } while (i < 4);
            if (!DWC_Ping(cur)) {
                if (WfcLink_PollError((UnkStruct_02044088 *)o)) {
                    WfcLink_HandleError((WfcLink *)o);
                }
            }
        }
    }
}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

BOOL WfcLink_Transmit(WfcLink *p, const NetPacketHeader *m, s32 flag) {
    u8 ret;
    ret = TRUE;
    if (flag == 0) {
        p->isSendingDirect = ret;
        if (m->destination != DWC_SendUnreliableBitmap(m->destination, m, m->size)) {
            if (WfcLink_PollError((UnkStruct_02044088 *)p)) {
                WfcLink_HandleError(p);
            }
            ret = FALSE;
        }
        p->isSendingDirect = 0;
    } else {
        u32 i;
        u32 mask;
        for (i = 0; i < 4; i++) {
            if ((m->destination & (1 << i)) && p->sendQueue[i] == 0) {
                ((BOOL (*)(u8))DWC_IsSendableReliable)(i);
            }
        }
        mask = m->destination;
        if (mask) {
            WfcSendNode *q = (WfcSendNode *)NetPacketHeap_Alloc(((u8 *)&p->base.packetHeap), m->size + 0x14);
            q->pendingMask = mask;
            q->sentMask = 0;
            MI_CpuCopy8(m, &(*(u32 *)&q->packet), m->size);
            for (i = 0; i < 4; i++) {
                q->next[i] = 0;
                if (mask & (1 << i)) {
                    if (p->sendQueue[i] == 0) {
                        p->sendQueue[i] = q;
                    } else {
                        WfcSendNode *e = p->sendQueue[i];
                        while (e->next[i]) {
                            e = e->next[i];
                        }
                        e->next[i] = q;
                    }
                }
            }
        }
    }
    return ret;
}

void WfcLink_CloseTimedOutPeers(WfcLink *o) {
    u32 i;
    if (((BOOL (*)(WfcLink *))DWC_IsServerMyself)(o)) {
        for (i = 0; i < 4; i++) {
            if (((u8 *)o)[i + 0x3359] != 0) {
                ((u8 *)o)[i + 0x3359] = 0;
                if (((BOOL (*)(u8))DWC_CloseConnectionHard)(i)) {
                    if (WfcLink_PollError((UnkStruct_02044088 *)o)) {
                        WfcLink_HandleError(o);
                    }
                }
            }
        }
    }
}

void WfcLink_HandleHostConnected(WfcLink *o, BOOL a, BOOL b, BOOL c) {
    u32 prev;
    u32 cur;
    u32 bits;
    u32 i;
    if (a) {
        WfcLink_PollError((UnkStruct_02044088 *)o);
        return;
    }
    if (b && c) {
        o->base.state = 4;
        return;
    }
    if (!b) {
        WfcLink_AddPeer(o, DWC_GetMyAID());
        prev = NetSession_GetPlayerMask((s32)o->base.session);
        cur = DWC_GetAIDBitmap();
        bits = cur & (prev ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & bits) {
                WfcLink_AddPeer(o, i);
            }
        }
        o->base.session->wfcGroupId = DWC_GetGroupID();
        o->base.state = 7;
    }
}

void WfcLink_HandleJoinConnected(WfcLink *o, BOOL a, BOOL b, BOOL c, BOOL d) {
    u32 x;
    u32 y;
    u32 prev;
    u32 cur;
    u32 bits;
    u32 i;
    DWC_GetLastErrorEx(&x, &y);
    if (y == 1 || (!a && d && !c && b)) {
        DWC_ClearError();
        NetEventQueue_PushSimple((u8 *)(u32)o->base.eventQueue, 5);
        o->base.state = 4;
        return;
    }
    if (a) {
        WfcLink_PollError((UnkStruct_02044088 *)o);
        return;
    }
    if (b && c) {
        o->base.state = 4;
        return;
    }
    if (!b) {
        if (c) {
            o->base.state = 7;
            WfcLink_AddPeer(o, DWC_GetMyAID());
        }
        prev = NetSession_GetPlayerMask((s32)o->base.session);
        cur = DWC_GetAIDBitmap();
        bits = cur & (prev ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & bits) {
                WfcLink_AddPeer(o, i);
            }
        }
        o->base.session->wfcGroupId = DWC_GetGroupID();
    }
}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

void WfcLink_AddPeer(WfcLink *p, u32 aid) {
    if (aid == DWC_GetMyAID()) {
        u32 i;
        DWC_SetUserRecvCallback((s32)((void (*)(void))WfcLink_OnReceive), 0);
        DWC_SetUserSendCallback((s32)((void (*)(void))WfcLink_OnSent), 0);
        DWC_SetUserRecvTimeoutCallback((s32)((void (*)(void))WfcLink_OnReceiveTimeout), 0);
        DWC_SetConnectionClosedCallback((s32)WfcLink_OnConnectionClosed, 0);
        DWC_SetUserPingCallback((s32)((void (*)(void))WfcLink_OnPing), 0);
        ((BOOL (*)(WfcLink *))WfcLink_PollError)(p);
        for (i = 0; i < 4; i++) {
            ((u32 *)&p->latency)[i] = 0;
        }
        p->readyMask = 0;
        ((void (*)(u32, u8))NetSession_Join)((u32)p->base.session, aid);
    } else {
        ((u32 *)&p->recvBuffers)[aid] = ((u32 (*)(u32, u32, u16))NetHeap_Alloc)((u32)p->base.heap, 0x400, aid + 0x32);
        ((void (*)(u8, u32, u32))DWC_SetRecvBuffer)(aid, ((u32 *)&p->recvBuffers)[aid], 0x400);
        DWC_SetRecvTimeoutTime(aid, 10000);
        ((BOOL (*)(WfcLink *))WfcLink_PollError)(p);
        ((void (*)(u32, u8))NetSession_AddPlayer)((u32)p->base.session, aid);
    }
}

void WfcLink_OnReceive(u32 n, u32 a, u32 b) {
    WfcLink *o = (*(UnkStruct_02117838 *)&sWfcLinkState).wl;
    *(u32 *)((u8 *)o + 0x3340) |= 1 << n;
    ((void (*)(NetSession *, u32, u32))NetSession_ReceivePacket)(o->base.session, a, b);
    WfcLink_PollError((UnkStruct_02044088 *)o);
}

void WfcLink_OnSent(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4) + 0x3358) == 0) {
        s32 t1 = *(u32 *)((u8 *)(t0 + 0x3360) + ((s32)p1 << 2));
        if (t1 != 0) {
            *(u16 *)((u8 *)t1 + 0x12) = (*(u16 *)((u8 *)t1 + 0x12) & ~(1 << p1));
            *(u16 *)((u8 *)t1 + 0x10) = (~(1 << p1) & *(u16 *)((u8 *)t1 + 0x10));
            *(u32 *)((u8 *)(t0 + 0x3360) + ((s32)p1 << 2)) = *(u32 *)((u8 *)t1 + ((s32)p1 << 2));
            if (*(u16 *)((u8 *)t1 + 0x10) == 0) {
                ((s32 (*)(...))NetPacketHeap_Free)((t0 + 0x3194), t1, t1, (t0 + 0x3360));
            }
        }
    }
    WfcLink_PollError((UnkStruct_02044088 *)t0);
}

void WfcLink_OnReceiveTimeout(s32 p0) {
    *(u8 *)((u8 *)(*(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4) + (s32)p0) + 0x3359) = 1;
}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

static inline void FreePeers(WfcLink *p, u8 aid) {
    WfcSendNode *e = p->sendQueue[aid];
    if (e) {
        WfcSendNode **head = (WfcSendNode **)((u8 *)p + aid * 4 + 0x3360);
        do {
            *head = e->next[aid];
            e->pendingMask &= ~(1 << aid);
            if (*(volatile u16 *)&e->pendingMask == 0) {
                NetPacketHeap_Free(((u8 *)&p->base.packetHeap), (s32)e);
            }
        } while ((e = *head) != 0);
    }
}

void WfcLink_OnConnectionClosed(s32 err, u32 a, u32 b, u16 aid) {
    WfcLink *p = sWfcLinkState.link;
    s32 bit;
    if (err) {
        WfcLink_PollError((UnkStruct_02044088 *)p);
        return;
    }
    bit = 1 << aid;
    p->readyMask &= ~bit;
    if (NetSession_GetPlayerMask((u32)p->base.session) & bit) {
        if (NetSession_IsJoined((u32)p->base.session) && aid == NetSession_GetLocalPlayer((u32)p->base.session)) {
            NetSession_Leave((u8 *)(u32)p->base.session);
        } else {
            ((void (*)(u32, u8))NetSession_RemovePlayer)((u32)p->base.session, aid);
            FreePeers(p, aid);
            NetHeap_Free((u8 *)(u32)p->base.heap, ((u32 *)&p->recvBuffers)[aid]);
            ((u32 *)&p->recvBuffers)[aid] = 0;
        }
    }
    if (b && !a) {
        if (DWC_GetNumConnectionHost() > 1) {
            DWC_CloseAllConnectionsHard();
        }
    }
}

void WfcLink_OnPing(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4);
    *(u32 *)((u8 *)(*(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4) + ((s32)p1 << 2)) + 0x3348) = p0;
    *(u32 *)((u8 *)t0 + 0x333c) = 0;
}

void WfcLink_InitRanking(UnkStruct_020452e8 *o) {
    u32 r = DWC_RnkInitialize((u32)data_02108224, (UnkStruct_0208efd8 *)o->unk3270);
    u8 one = 1;
    BOOL flag = TRUE;
    switch (r) {
    case 0:
        flag = FALSE;
        o->unk31b5 = one;
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        o->unk31b5 = one;
        break;
    case 4:
        o->b.freeCount = 4;
        NetEventQueue_PushSimple((u8 *)o->b.allocCount, 5);
        break;
    case 5:
        o->b.freeCount = 4;
        NetEventQueue_PushSimple((u8 *)o->b.allocCount, 5);
        break;
    case 6:
        o->b.freeCount = 4;
        NetEventQueue_PushSimple((u8 *)o->b.allocCount, 5);
        break;
    }
    if (flag) {
        if (WfcLink_PollError((UnkStruct_02044088 *)&o->b)) {
            WfcLink_HandleError((WfcLink *)&o->b);
        }
    }
    if (!flag && o->unk31b8 == 0) {
        NetEventQueue_PushSimple((u8 *)o->b.allocCount, 2);
    }
}

s32 WfcLink_IsRankingReady(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x31b5);
}

void WfcLink_ForceError(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x31b6) = 1;
    s32 t0 = ((s32 (*)(...))NetEventQueue_New)(*(u32 *)((u8 *)p0 + 0xc), 0xd, 8);
    *(u32 *)((u8 *)t0 + 0xc) = 0xcb20;
    *(u32 *)((u8 *)t0 + 0x10) = 6;
    NetEventQueue_Push((u8 *)*(u32 *)((u8 *)p0 + 0xc), (u8 *)t0);
}

#pragma thumb reset

