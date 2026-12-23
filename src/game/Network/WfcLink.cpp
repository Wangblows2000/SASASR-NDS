// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/WfcLink.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetSession.h"
#include "libs/DWC/auth/dwc_prof.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/base/dwc_connectinet.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_ingamesn.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/ranking/dwc_ranking.h"
#include "libs/DWC/transport/dwc_transport.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct UnkConn_02042434 UnkConn_02042434;
typedef struct UnkG_020448f8 UnkG_020448f8;
typedef struct UnkMsg_02043b38 UnkMsg_02043b38;
typedef struct UnkMsg_0204445c UnkMsg_0204445c;

struct UnkG_020448f8 {
    u32 f0;
    void *f4;
};

struct UnkMsg_02043b38 {
    u16 f0;
    u16 size;
    NetPacketHeader hdr;
    u8 data[1];
};

struct UnkMsg_0204445c {
    u8 data[0x18];
    u16 mode;
};

extern "C" void _ZdlPv(void *p);

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

UnkStruct_wlobj *WfcLink_ctor(UnkStruct_wlobj *p, u32 a, u32 b, u32 c, u32 *cfg, u32 e) {
    u32 i;
    NetLink_ctor((UnkStruct_0204323c *)p, 3, a, b, c);
    NetPacketHeap_ctor(p->sub, a, 0x2000);
    p->vt = (u32)&WfcLink_vtable;
    sWfcLinkState.link = (WfcLink *)p;
    p->cfg[0] = cfg[0];
    p->cfg[1] = cfg[1];
    p->cfg[2] = cfg[2];
    p->cfg[3] = cfg[3];
    p->cfg[4] = cfg[4];
    p->f31b8 = 0;
    p->f31bc = 0;
    p->f31c0 = 0;
    p->f31b3 = 0;
    p->f31b4 = 0;
    p->f31b5 = 0;
    p->f31b2 = 0;
    p->f3330 = 0;
    p->f3334 = *(vu32 *)0x02fffc3c;
    p->f3338 = 0;
    p->f333c = 0;
    p->f3358 = 1;
    p->f31b1 = 0;
    p->f31b6 = 0;
    p->f31af = 0;
    p->f31b7 = 0;
    p->f3340 = 0;
    p->f3344 = -1;
    DWC_ClearError();
    for (i = 0; i < 4; i++) {
        p->f3348[i] = 0;
        p->f3359[i] = 0;
        p->f3320[i] = 0;
    }
    MIi_CpuCopy16((const void *)NetSession_GetLocalName(p->h), p->f3284, 0x18);
    p->f329c = 0xffff;
    for (i = 0; i < 0x40; i++) {
        p->f329e[i] = 0;
    }
    p->f3370 = e;
    p->f31b0 = 1;
    return p;
}

s32 WfcLink_dtor(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4) = 0;
    ((s32 (*)(...))NetPacketHeap_dtor)(((u8 *)p0 + 0x3194), 0);
    NetLink_dtorBase((NetLink *)p0);
    return (s32)p0;
}

s32 WfcLink_deletingDtor(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4) = 0;
    ((s32 (*)(...))NetPacketHeap_dtor)(((u8 *)p0 + 0x3194), 0);
    NetLink_dtorBase((NetLink *)p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void WfcLink_GetLinkLevel(void) {
    DWC_GetLinkLevel();
}

s32 WfcLink_IsMatchSuspended(void) {
    s32 t0 = DWC_GetSuspendMatch();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

s32 WfcLink_IsFinished(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x31b1);
}

void WfcLink_RequestLogin(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 0);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_RequestRankingInit(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 2);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_RequestRankingShutdown(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 3);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_Shutdown(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 1);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_RequestFriendMatch(s32 p0, s32 p1) {
    s32 t0 = (s32)NetLink_NewDataMessage((u8 *)p0, 4, 8);
    MI_CpuCopy8((const void *)p1, (void *)(t0 + 0x4), 8);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_RequestAnybodyMatch(s32 p0, s32 p1) {
    s32 t0 = (s32)NetLink_NewDataMessage((u8 *)p0, 5, 3);
    MI_CpuCopy8((const void *)p1, (void *)(t0 + 0x4), 3);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_RequestHostGame(s32 p0, s32 p1) {
    s32 t0 = (s32)NetLink_NewDataMessage((u8 *)p0, 6, 8);
    MI_CpuCopy8((const void *)p1, (void *)(t0 + 0x4), 8);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_RequestJoinFriend(s32 p0, s32 p1) {
    s32 t0 = (s32)NetLink_NewDataMessage((u8 *)p0, 7, 4);
    MI_CpuCopy8((const void *)p1, (void *)(t0 + 0x4), 4);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_RequestSuspendMatch(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 9);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, 5);
}

void WfcLink_RequestResumeMatch(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 0xa);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, 5);
}

struct UnkThr_02043aec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3();
};

extern "C" {

void WfcLink_RequestUpdateServers(UnkThr_02043aec *o)
{
    if (((u8 *)o)[0x31af] == 0 && !o->v3()) {
        NetLink_PostMessage((NetLink *)o, NetLink_NewMessage((u8 *)o, 8), 0x28);
    }
}

}

void WfcLink_RequestLeaveMatch(s32 p0) {
    s32 t0 = (s32)NetLink_NewMessage((u8 *)p0, 0xb);
    NetLink_PostMessage((NetLink *)p0, (void *)t0, -1);
}

void WfcLink_SendData(u8 *o, const void *src, u32 len, s32 max)
{
    UnkMsg_02043b38 *m = ((UnkMsg_02043b38 * (*)(u8 *, u32, u32))NetLink_NewDataMessage)(o, 0xc, len + 4);
    NetPacketHeader *h = &m->hdr;
    h->type = 0x37;
    h->size = len + 4;
    h->sender = NetSession_GetLocalPlayer((s32)*(void **)(o + 4));
    h->destination = NetSession_GetRemotePlayerMask((u8 *)*(void **)(o + 4));
    MI_CpuCopy8(src, h + 1, len);
    NetLink_PostMessage((NetLink *)o, m, max);
}

void WfcLink_SendPacket(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 v0 = 0xe;
    if ((s32)p2 == 0) {
        v0 = 0xd;
    }
    s32 t1 = ((s32 (*)(...))NetLink_NewDataMessage)(p0, v0, ((u32)*(u32 *)p1 >> 0x10));
    MI_CpuCopy8(p1, (void *)(t1 + 0x4), ((u32)*(u32 *)p1 >> 0x10));
    NetLink_PostMessage((NetLink *)p0, (void *)t1, p3);
}

#pragma thumb reset

typedef struct UnkNode_02043be4 {
    u32 next[4];
    u16 f10;
} UnkNode_02043be4;

struct UnkMsg_02043be4 {
    u16 f0;
    u16 type;
    u32 f4;
    u32 f8;
};

struct UnkMgr_02043be4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const void *p, s32 flag);
    void *f4;
    void *f8;
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 f3194[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac;
    u8 f31ad;
    u8 pad31ae;
    u8 f31af;
    u8 f31b0;
    u8 pad31b1[4];
    u8 f31b5;
    u8 f31b6;
    u8 pad31b7[0x3320 - 0x31b7];
    void *f3320[8];
    u32 f3340;
    u32 f3344;
    u8 pad3348[0x3360 - 0x3348];
    UnkNode_02043be4 *f3360[8];
};

#pragma thumb on

static inline void Poll(UnkMgr_02043be4 *o)
{
    if (((BOOL (*)(UnkMgr_02043be4 *))WfcLink_PollError)(o)) {
        ((void (*)(UnkMgr_02043be4 *))WfcLink_HandleError)(o);
    }
}

void WfcLink_HandleMessage(UnkMgr_02043be4 *o, const UnkMsg_02043be4 *m)
{
    u32 n;
    u32 idx;
    u32 bit;

    switch (m->type) {
    case 0:
        if (o->f31b6 == 0 && ((BOOL (*)(UnkMgr_02043be4 *))WfcLink_ConnectInternet)(o)) {
            ((void (*)(UnkMgr_02043be4 *))WfcLink_Login)(o);
        }
        break;
    case 2:
        if (o->f31b6 == 0) {
            ((void (*)(UnkMgr_02043be4 *))WfcLink_InitRanking)(o);
        }
        break;
    case 3:
        if (o->f31b6 == 0) {
            DWC_RnkShutdown();
            o->f31b5 = 0;
            NetEventQueue_PushSimple((u8 *)o->fc, 3);
        }
        break;
    case 1:
        ((void (*)(UnkMgr_02043be4 *))WfcLink_HandleShutdown)(o);
        break;
    case 4:
        if (o->f31b6 == 0) {
            o->f31a8 = 3;
            DWC_AddMatchKeyInt(0, (const char *)&data_021081c4, (u32)&(*(u8 *)&sWfcLinkState));
            DWC_AddMatchKeyString(0, (const char *)&data_021081d0, sWfcMatchKeyStrings);
            if (DWC_ConnectToFriendsAsync(2, (u8 *)m->f8, ((const u8 *)m)[7], ((const u8 *)m)[4], (u32)((void (*)(void))WfcLink_OnFriendMatchConnected), 0, (u32)WfcLink_OnNewClient, 0,
                              (u32)((void (*)(void))WfcLink_EvaluateFriendMatch), 0, (u32)((void (*)(void))WfcLink_OnConnectionAttempt), 0, 0) == 0) {
                Poll(o);
            } else {
                o->f10 = 6;
            }
        }
        break;
    case 5:
        if (o->f31b6 == 0) {
            ((void (*)(UnkMgr_02043be4 *, const void *))WfcLink_StartAnybodyMatch)(o, &m->f4);
        }
        break;
    case 6:
        if (o->f31b6 == 0) {
            ((void (*)(UnkMgr_02043be4 *, const void *))WfcLink_StartHosting)(o, &m->f4);
        }
        break;
    case 7:
        if (o->f31b6 == 0) {
            o->f31a8 = 5;
            n = m->f4;
            o->f3344 = n;
            o->f10 = 6;
            if (DWC_ConnectToGameServerAsync(2, n, (u32)((void (*)(void))WfcLink_OnJoinConnected), 0, (u32)WfcLink_OnNewClient, 0, (u32)((void (*)(void))WfcLink_OnConnectionAttempt), 0, 0) == 0) {
                o->f10 = 4;
                Poll(o);
            }
            o->f31b0 = 0;
            Poll(o);
        }
        break;
    case 8:
        if (o->f31b6 == 0 && o->v3() == 0 && o->f31af == 0) {
            o->f31ad = 0;
            o->f31af = 1;
            if (DWC_UpdateServersAsync(0, (u32)((void (*)(void))WfcLink_OnServersUpdated), 0, (u32)((void (*)(void))WfcLink_OnFriendStatus), 0, (u32)((void (*)(void))WfcLink_OnFriendDeleted), 0) == 0) {
                Poll(o);
                o->f31af = 0;
            } else {
                while (o->f31ad == 0) {
                    OS_Sleep(0x10);
                    DWC_ProcessFriendsMatch();
                    Poll(o);
                    if (o->f31b6 != 0) {
                        break;
                    }
                }
                o->f31af = 0;
            }
            NetEventQueue_PushSimple((u8 *)o->fc, 0xc);
        }
        break;
    case 9:
        if (o->f31b6 == 0) {
            o->f31b0 = 1;
            n = 10;
            while (((s32 (*)(s32, void *, s32))DWC_RequestSuspendMatchAsync)(1, (void *)WfcLink_OnSuspendMatch, 0) == 0 && n-- != 0) {
                OS_Sleep(100);
            }
        }
        break;
    case 10:
        if (o->f31b6 == 0) {
            o->f31b0 = 0;
            n = 10;
            while (((s32 (*)(s32, void *, s32))DWC_RequestSuspendMatchAsync)(0, (void *)WfcLink_OnSuspendMatch, 0) == 0 && n-- != 0) {
                OS_Sleep(100);
            }
        }
        break;
    case 11:
        if (o->f31b6 == 0) {
            DWC_CloseAllConnectionsHard();
            if (((BOOL (*)(void *))NetSession_IsJoined)(o->f4)) {
                idx = NetSession_GetLocalPlayer((s32)o->f4);
                bit = 1 << idx;
                o->f3340 &= ~bit;
                if (((u32 (*)(void *))NetSession_GetPlayerMask)(o->f4) & bit) {
                    if (((BOOL (*)(void *))NetSession_IsJoined)(o->f4) && NetSession_GetLocalPlayer((s32)o->f4) == idx) {
                        ((void (*)(void *))NetSession_Leave)(o->f4);
                    } else {
                        UnkNode_02043be4 *p;
                        u8 i8;
                        ((void (*)(void *, u8))NetSession_RemovePlayer)(o->f4, idx);
                        i8 = idx;
                        p = o->f3360[i8];
                        if (p != 0) {
                            do {
                                o->f3360[i8] = (UnkNode_02043be4 *)p->next[i8];
                                p->f10 &= ~(1 << i8);
                                if (*(volatile u16 *)&p->f10 == 0) {
                                    NetPacketHeap_Free(o->f3194, (s32)p);
                                }
                                p = o->f3360[i8];
                            } while (p != 0);
                        }
                        NetHeap_Free((u8 *)o->f8, (s32)o->f3320[idx]);
                        o->f3320[idx] = 0;
                    }
                }
            }
            o->f10 = 4;
            o->f31b0 = 1;
        }
        break;
    case 12:
        if (o->f31b6 == 0) {
            o->v7(&m->f4, 1);
        }
        break;
    case 13:
        if (o->f31b6 == 0) {
            o->v7(&m->f4, 0);
        }
        break;
    case 14:
        if (o->f31b6 == 0) {
            o->v7(&m->f4, 1);
        }
        break;
    }
}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

static inline u32 OS_VCOUNT(void) { return *(vu32 *)0x02fffc3c; }

void WfcLink_Update(WfcLink *p) {
    if (NetLink_GetState((u8 *)p) == 7) {
        WfcSendNode *o;
        u32 i;
        if (p->lastStateFrame + 4u <= OS_VCOUNT()) {
            p->lastStateFrame = OS_VCOUNT();
            NetSession_SendUpdate((NetSession *)(u32)p->base.session, (UnkConn_02042434 *)p);
        }
        WfcLink_PingNextPeer((UnkStruct_02044dd8 *)p);
        for (i = 0; i < 4; i++) {
            o = p->sendQueue[i];
            if (o) {
                s32 bit = 1 << i;
                if (!(o->sentMask & bit) && (p->readyMask & bit) && ((BOOL (*)(u8))DWC_IsSendableReliable)(i)) {
                    o->sentMask |= bit;
                    p->isSendingDirect = 0;
                    if (!((BOOL (*)(u8, u32 *, u32))DWC_SendReliable)(i, &(*(u32 *)&o->packet), (*(u32 *)&o->packet) >> 16)) {
                        o->sentMask &= ~bit;
                    }
                }
            }
        }
        WfcLink_CloseTimedOutPeers(p);
    }
    if (p->isLoggedIn) {
        DWC_ProcessFriendsMatch();
    }
    if (WfcLink_PollError((UnkStruct_02044088 *)p)) {
        WfcLink_HandleError(p);
    }
}

BOOL WfcLink_PollError(UnkStruct_02044088 *o)
{
    u32 a;
    u32 b;
    u32 r = DWC_GetLastErrorEx(&a, &b);
    if (b != 0 && (o->f31bc == 0 || o->f31bc == 1)) {
        if (b == 1) {
            NetEventQueue_PushSimple((u8 *)o->fc, 5);
        } else {
            u8 *m = ((u8 * (*)(u32, s32, s32))NetEventQueue_New)(o->fc, 13, 8);
            *(u32 *)(m + 0xc) = a;
            *(u32 *)(m + 0x10) = b;
            NetEventQueue_Push((u8 *)o->fc, m);
        }
        o->f31b8 = r;
        o->f31bc = b;
        o->f31c0 = b;
    }
    DWC_ClearError();
    if (o->f31bc != 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

void WfcLink_HandleError(WfcLink *p) {
    BOOL ret = FALSE;
    switch (p->pendingErrorType) {
    case 3:
        p->isLoggedIn = ret;
        p->isFriendsMatchInited = ret;
        if (DWC_GetNumConnectionHost() > 1) {
            DWC_CloseAllConnectionsHard();
        }
        DWC_ShutdownFriendsMatch();
        p->base.state = 3;
        if (p->errorCode != 9) {
            p->errorCode = 0;
            p->errorType = 0;
        }
        p->pendingErrorType = 0;
        ret = TRUE;
        p->hasFailed = ret;
        break;
    case 4:
        if (p->isRankingInited) {
            DWC_RnkShutdown();
        }
        p->isRankingInited = 0;
        if (p->errorCode != 9) {
            p->errorCode = 0;
            p->errorType = 0;
        }
        break;
    case 5:
        ret = TRUE;
        break;
    case 6:
        if (p->isFriendsMatchInited) {
            p->isLoggedIn = ret;
            p->isFriendsMatchInited = ret;
            if (DWC_GetNumConnectionHost() > 1) {
                DWC_CloseAllConnectionsHard();
                p->unk_31b0 = ret;
            }
            DWC_ShutdownFriendsMatch();
        }
        if (NetLink_GetState((u8 *)p) == 6) {
            p->base.state = 4;
        }
        if (p->isRankingInited) {
            DWC_RnkShutdown();
        }
        p->isRankingInited = 0;
        ret = TRUE;
        break;
    case 2:
        if (p->errorCode != 9) {
            p->errorCode = ret;
            p->errorType = ret;
        }
        break;
    case 0:
    case 1:
    case 7:
        break;
    }
    p->pendingErrorType = 0;
    if (ret) {
        p->hasFailed = 1;
    }
}

BOOL WfcLink_WaitNameCheck(u8 *o, s32 flag)
{
    s32 s = DWC_CheckProfanityProcess();
    while (s == 1) {
        OS_Sleep(16);
        if (flag == 1) {
            DWC_ProcessFriendsMatch();
        }
        if (WfcLink_PollError((UnkStruct_02044088 *)o)) {
            WfcLink_HandleError((WfcLink *)o);
            return FALSE;
        }
        if (o[0x31b6] != 0) {
            return FALSE;
        }
        s = DWC_CheckProfanityProcess();
    }
    switch (s) {
    case 0:
    default:
        return TRUE;
    case 3:
        if (WfcLink_PollError((UnkStruct_02044088 *)o)) {
            WfcLink_HandleError((WfcLink *)o);
        }
        return FALSE;
    case 2:
        return TRUE;
    }
}

BOOL WfcLink_ConsumeUserDataDirty(WfcLink *o)
{
    u32 s = OS_DisableInterrupts();
    BOOL r = ((s32 (*)(void *))DWC_CheckDirtyFlag)(o->userData) != 0 ? TRUE : FALSE;
    if (r) {
        ((void (*)(void *))DWC_ClearDirtyFlag)(o->userData);
    }
    OS_RestoreInterrupts(s);
    return r;
}

s32 WfcLink_ConsumeFriendsChanged(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u8 *)((u8 *)p0 + 0x31b2);
    *(u8 *)((u8 *)p0 + 0x31b2) = 0;
    ((s32 (*)(...))OS_RestoreInterrupts)(t0, 0x31b2, 0);
    return t1;
}

s32 WfcLink_CanChangeFriendList(void) {
    s32 t0 = DWC_CanChangeFriendList();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

s32 WfcLink_GetFriendStatus(s32 p0, s32 p1, u8 *p2) {
    if ((u32)(s32)p1 < (u32)0x40) {
        s32 v0;
        if ((s32)p2 != 0) {
            s32 t1 = *(u16 *)((u8 *)((s32)p0 + ((s32)p1 << 1)) + 0x329e);
            *(u16 *)p2 = t1;
            v0 = t1;
        }
        s32 t2 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x3370) + 0x28) + 0x14))(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x3370) + 0x28), p1, *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x3370) + 0x28) + 0x14), v0);
        s32 t3 = ((s32 (*)(...))DWC_GetFriendStatus)(t2, 0);
        return t3;
    }
    if ((s32)p2 != 0) {
        *(u16 *)p2 = 0;
    }
    return 0;
}

struct UnkObj_02044328 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void *v5(u32 idx);
};

struct UnkSub_02044328_WfcLink_GetFriendPlayerCount {
    u8 pad[0x28];
    UnkObj_02044328 *f28;
};

struct UnkStruct_02044328_WfcLink_GetFriendPlayerCount {
    u8 pad[0x3370];
    UnkSub_02044328_WfcLink_GetFriendPlayerCount *f3370;
};

extern "C" {

u8 WfcLink_GetFriendPlayerCount(UnkStruct_02044328_WfcLink_GetFriendPlayerCount *o, u32 idx, u8 *out)
{
    u8 r = 0;
    if (idx < 0x40) {
        ((void (*)(void *, u8 *, u8 *, s32))DWC_GetFriendStatusSC)(o->f3370->f28->v5(idx), out, &r, 0);
    } else {
        *out = 0;
    }
    return r;
}

}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

BOOL WfcLink_ConnectInternet(WfcLink *p) {
    if (p->errorCode != 9) {
        p->errorCode = 0;
        p->errorType = 0;
    }
    DWC_ClearError();
    p->base.state = 3;
    MI_CpuFill8(p->sendQueue, 0, 0x10);
    DWC_InitInetEx(((u8 *)&p->inetControl), 2, 1, 0x14);
    DWC_ConnectInetAsync();
    if (WfcLink_PollError((UnkStruct_02044088 *)p)) {
        WfcLink_HandleError(p);
        return FALSE;
    }
    do {
        DWC_ProcessInet();
        if (WfcLink_PollError((UnkStruct_02044088 *)p)) {
            break;
        }
        OS_Sleep(4);
        if (DWC_CheckInet()) {
            break;
        }
    } while (!p->hasFailed);
    if (p->errorCode || WfcLink_PollError((UnkStruct_02044088 *)p)) {
        WfcLink_HandleError(p);
        return FALSE;
    }
    if (p->hasFailed) {
        return FALSE;
    }
    if (DWC_GetInetStatus() != 4) {
        if (WfcLink_PollError((UnkStruct_02044088 *)p)) {
            WfcLink_HandleError(p);
        }
        return FALSE;
    }
    if (DWC_GetApInfo(&p->apInfo)) {
        switch (p->apInfo.apType) {
        case 0:
        case 1:
        case 2:
            break;
        default:
            p->apInfo.ssid[0] = 0;
            break;
        }
    } else {
        MI_CpuFill8(&p->apInfo, 0, 0x40);
    }
    return TRUE;
}

#pragma thumb reset

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

static inline BOOL IsOn(void) {
    if (DWC_GetSuspendMatch()) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static inline void SetMode(WfcLink *p, u16 mode) {
    if (p->ownStatus != mode) {
        p->ownStatus = mode;
        if (p->isLoggedIn) {
            UnkMsg_0204445c m;
            MIi_CpuCopy16(((u8 *)&p->name), &m, 0x18);
            m.mode = mode;
            DWC_SetOwnStatusData((u32)&m, 0x1a);
        }
    }
}

void WfcLink_UpdateOwnStatus(WfcLink *p) {
    if (p->matchMode == 4) {
        if (IsOn()) {
            SetMode(p, 2);
        } else {
            SetMode(p, 1);
        }
    } else {
        SetMode(p, 0);
    }
}

#pragma thumb reset

struct UnkDev_02044524 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void *get(u32 i);
};

typedef struct {
    u8 pad0[0x28];
    UnkDev_02044524 *f28;
} UnkSys_02044524;

typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u16 data[0xc];
    u16 z;
} UnkInfo_02044524;

struct UnkMgr_02044524 {
    virtual void v0();
    u8 pad4[8];
    u32 fc;
    u32 f10;
    u8 pad14[0x31ac - 0x14];
    u8 f31ac;
    u8 f31ad;
    u8 pad31ae;
    u8 f31af;
    u8 pad31b0[3];
    u8 f31b3;
    u8 f31b4;
    u8 pad31b5;
    u8 f31b6;
    u8 f31b7;
    u32 f31b8;
    u8 pad31bc[0x3270 - 0x31bc];
    u32 f3270;
    u32 f3274;
    u32 f3278;
    u8 pad327c[0x3284 - 0x327c];
    u8 f3284[0x18];
    u16 f329c;
    u16 f329e[0x40];
    u8 pad331e[0x3370 - 0x331e];
    UnkSys_02044524 *f3370;
};

#pragma thumb on

static inline void Poll_02044524(UnkMgr_02044524 *o)
{
    if (((BOOL (*)(UnkMgr_02044524 *))WfcLink_PollError)(o)) {
        WfcLink_HandleError((WfcLink *)o);
    }
}

void WfcLink_Login(UnkMgr_02044524 *o)
{
    UnkInfo_02044524 info;
    s32 cnt;
    void *ptr;
    u32 y;
    u32 x;
    u32 i;

    o->f10 = 3;
    DWC_InitFriendsMatch((UnkObj_02090e44 *)o->f3270, 0x2d72, (char *)&data_021081dc, 0, 0, o->f3274, o->f3278);
    o->f31b4 = 1;
    o->f31ac = 0;
    o->f31b7 = 1;
    if (DWC_LoginAsync((const u16 *)o->f3284, 0, (u32)((void (*)(void))WfcLink_OnLogin), 0) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    while (o->f31ac == 0) {
        OS_Sleep(0x10);
        DWC_ProcessFriendsMatch();
        Poll_02044524(o);
        if (o->f31b6 != 0) {
            break;
        }
    }
    if (o->f31b8 != 0) {
        WfcLink_HandleError((WfcLink *)o);
        o->f31b7 = 0;
        return;
    }
    if (o->f31b6 != 0) {
        return;
    }
    o->f31b3 = 1;
    o->f329c = 0xffff;
    if (*(volatile u16 *)&o->f329c != 0) {
        o->f329c = 0;
        if (*(volatile u8 *)&o->f31b3 != 0) {
            MIi_CpuCopy16(o->f3284, info.data, 0x18);
            {
                u16 *d = info.data;
                d[0xc] = 0;
                DWC_SetOwnStatusData((u32)d, 0x1a);
            }
        }
    }
    DWC_SetBuddyFriendCallback((s32)WfcLink_OnBuddyFriend, 0);
    if (DWC_GetIngamesnCheckResult() == 2) {
        NetEventQueue_PushSimple((u8 *)o->fc, 4);
        o->f31b7 = 0;
        return;
    }
    ptr = o->f3284;
    if (((s32 (*)(void *, s32, s32, s32, void *, s32 *, s32))DWC_CheckProfanityExAsync)(&ptr, 1, 0, 0, &x, &cnt, 0x80) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    if (((BOOL (*)(UnkMgr_02044524 *, s32))WfcLink_WaitNameCheck)(o, 1) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    if (cnt > 0) {
        NetEventQueue_PushSimple((u8 *)o->fc, 4);
        o->f31b7 = 0;
        return;
    }
    o->f31ad = 0;
    o->f31af = 1;
    if (DWC_UpdateServersAsync(0, (u32)((void (*)(void))WfcLink_OnServersUpdated), 0, (u32)((void (*)(void))WfcLink_OnFriendStatus), 0, (u32)((void (*)(void))WfcLink_OnFriendDeleted), 0) == 0) {
        Poll_02044524(o);
        o->f31af = 0;
    } else {
        while (o->f31ad == 0) {
            OS_Sleep(0x10);
            DWC_ProcessFriendsMatch();
            Poll_02044524(o);
            if (o->f31b6 != 0) {
                break;
            }
        }
        o->f31af = 0;
    }
    if (o->f31b8 == 0) {
        o->f10 = 4;
        NetEventQueue_PushSimple((u8 *)o->fc, 1);
    }
    o->f31b7 = 0;
    for (i = 0; i < 0x40; i++) {
        if (((s32 (*)(void *))DWC_IsValidFriendData)(o->f3370->f28->get(i)) != 0) {
            if (((s32 (*)(void *, UnkInfo_02044524 *, void *))DWC_GetFriendStatusData)(o->f3370->f28->get(i), &info, &y) == 6) {
                o->f329e[i] = info.f18;
            } else {
                o->f329e[i] = 0;
            }
        }
    }
}

void WfcLink_OnLogin(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4);
    if ((s32)p0 != 0) {
        ((s32 (*)(...))WfcLink_PollError)(t0, ((u8 *)&sWfcLinkState));
    }
    *(u8 *)((u8 *)t0 + 0x31ac) = 1;
}

void WfcLink_OnBuddyFriend(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWfcLinkState) + 0x4);
    *(u8 *)((u8 *)t0 + 0x31b2) = 1;
    s32 t1 = *(u32 *)((u8 *)t0 + 0x3370);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x28) + 0x1c))(*(u32 *)((u8 *)t1 + 0x28), p0, 0);
    }
}

void WfcLink_HandleShutdown(WfcLink *o)
{
    o->isLoggedIn = 0;
    WfcLink_HandleError(o);
    if (o->isFriendsMatchInited != 0) {
        if (DWC_GetNumConnectionHost() > 1) {
            DWC_CloseAllConnectionsHard();
        }
        DWC_ShutdownFriendsMatch();
        if (NetLink_GetState((u8 *)o) == 6) {
            o->base.state = 4;
        }
        o->isFriendsMatchInited = 0;
        o->unk_31b0 = 1;
    }
    if (NetLink_GetState((u8 *)o) == 7 || NetLink_GetState((u8 *)o) == 6 || NetLink_GetState((u8 *)o) == 4 || NetLink_GetState((u8 *)o) == 3) {
        o->base.state = 4;
    }
    if (o->isRankingInited != 0) {
        DWC_RnkShutdown();
        o->isRankingInited = 0;
    }
    if (NetLink_GetState((u8 *)o) != 9) {
        while (!DWC_CleanupInetAsync()) {
            OS_Sleep(4);
        }
        o->base.state = 9;
    }
    o->isFinished = 1;
}

s32 WfcLink_OnFriendMatchConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return ((s32 (*)(void *, u32, u32, u32, u32, u32, u32))WfcLink_HandleFriendMatchConnected)((*(UnkG_020448f8 *)&sWfcLinkState).f4, a, b, c, d, e, f);
}

void WfcLink_OnNewClient(void) {
}

s32 WfcLink_EvaluateFriendMatch(const char *s)
{
    s32 r = DWC_GetMatchIntValue((s32)s, (s32)((char *)&data_021081c4), -1);
    if (r < 0) {
        return 0;
    }
    if (r != 0) {
        return 0;
    }
    return 10;
}

s32 WfcLink_OnConnectionAttempt(void) {
    return 1;
}

#pragma thumb reset

