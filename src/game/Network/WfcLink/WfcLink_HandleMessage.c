// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct UnkNode_02043be4 {
    u32 next[4];
    u16 f10;
} UnkNode_02043be4;

typedef struct {
    u16 f0;
    u16 type;
    u32 f4;
    u32 f8;
} UnkMsg_02043be4;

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

extern "C" {
extern u8 data_021081c4;
extern u8 sWfcLinkState;
extern u32 sWfcMatchKeyStrings;
extern u8 data_021081d0;
BOOL WfcLink_ConnectInternet(UnkMgr_02043be4 *o);
void WfcLink_Login(UnkMgr_02043be4 *o);
void WfcLink_InitRanking(UnkMgr_02043be4 *o);
void DWC_RnkShutdown(void);
void NetEventQueue_PushSimple(u32 q, s32 v);
void WfcLink_HandleShutdown(UnkMgr_02043be4 *o);
void DWC_AddMatchKeyInt(s32 a, void *b, void *c);
void DWC_AddMatchKeyString(s32 a, void *b, u32 c);
s32 DWC_ConnectToFriendsAsync(s32 a, u32 b, u32 c, u32 d, void *e, u32 f, void *g, u32 h, void *i, u32 j, void *k, u32 l, u32 m);
BOOL WfcLink_PollError(UnkMgr_02043be4 *o);
void WfcLink_HandleError(UnkMgr_02043be4 *o);
void WfcLink_StartAnybodyMatch(UnkMgr_02043be4 *o, const void *p);
void WfcLink_StartHosting(UnkMgr_02043be4 *o, const void *p);
s32 DWC_ConnectToGameServerAsync(s32 a, u32 b, void *c, u32 d, void *e, u32 f, void *g, u32 h, u32 i);
s32 DWC_UpdateServersAsync(s32 a, void *b, u32 c, void *d, u32 e, void *f, u32 g);
void OS_Sleep(u32 ms);
void DWC_ProcessFriendsMatch(void);
s32 DWC_RequestSuspendMatchAsync(s32 a, void *cb, s32 c);
void DWC_CloseAllConnectionsHard(void);
BOOL NetSession_IsJoined(void *g);
u32 NetSession_GetLocalPlayer(void *g);
u32 NetSession_GetPlayerMask(void *g);
void NetSession_Leave(void *g);
void NetSession_RemovePlayer(void *g, u8 idx);
void NetPacketHeap_Free(void *p, UnkNode_02043be4 *n);
void NetHeap_Free(void *heap, void *p);
void WfcLink_OnFriendMatchConnected(void);
void WfcLink_OnNewClient(void);
void WfcLink_EvaluateFriendMatch(void);
void WfcLink_OnConnectionAttempt(void);
void WfcLink_OnJoinConnected(void);
void WfcLink_OnFriendDeleted(void);
void WfcLink_OnServersUpdated(void);
void WfcLink_OnFriendStatus(void);
void WfcLink_OnSuspendMatch(void);
void WfcLink_HandleMessage(UnkMgr_02043be4 *o, const UnkMsg_02043be4 *m);
}

#pragma thumb on

static inline void Poll(UnkMgr_02043be4 *o)
{
    if (WfcLink_PollError(o)) {
        WfcLink_HandleError(o);
    }
}

void WfcLink_HandleMessage(UnkMgr_02043be4 *o, const UnkMsg_02043be4 *m)
{
    u32 n;
    u32 idx;
    u32 bit;

    switch (m->type) {
    case 0:
        if (o->f31b6 == 0 && WfcLink_ConnectInternet(o)) {
            WfcLink_Login(o);
        }
        break;
    case 2:
        if (o->f31b6 == 0) {
            WfcLink_InitRanking(o);
        }
        break;
    case 3:
        if (o->f31b6 == 0) {
            DWC_RnkShutdown();
            o->f31b5 = 0;
            NetEventQueue_PushSimple(o->fc, 3);
        }
        break;
    case 1:
        WfcLink_HandleShutdown(o);
        break;
    case 4:
        if (o->f31b6 == 0) {
            o->f31a8 = 3;
            DWC_AddMatchKeyInt(0, &data_021081c4, &sWfcLinkState);
            DWC_AddMatchKeyString(0, &data_021081d0, sWfcMatchKeyStrings);
            if (DWC_ConnectToFriendsAsync(2, m->f8, ((const u8 *)m)[7], ((const u8 *)m)[4], WfcLink_OnFriendMatchConnected, 0, WfcLink_OnNewClient, 0,
                              WfcLink_EvaluateFriendMatch, 0, WfcLink_OnConnectionAttempt, 0, 0) == 0) {
                Poll(o);
            } else {
                o->f10 = 6;
            }
        }
        break;
    case 5:
        if (o->f31b6 == 0) {
            WfcLink_StartAnybodyMatch(o, &m->f4);
        }
        break;
    case 6:
        if (o->f31b6 == 0) {
            WfcLink_StartHosting(o, &m->f4);
        }
        break;
    case 7:
        if (o->f31b6 == 0) {
            o->f31a8 = 5;
            n = m->f4;
            o->f3344 = n;
            o->f10 = 6;
            if (DWC_ConnectToGameServerAsync(2, n, WfcLink_OnJoinConnected, 0, WfcLink_OnNewClient, 0, WfcLink_OnConnectionAttempt, 0, 0) == 0) {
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
            if (DWC_UpdateServersAsync(0, WfcLink_OnServersUpdated, 0, WfcLink_OnFriendStatus, 0, WfcLink_OnFriendDeleted, 0) == 0) {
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
            NetEventQueue_PushSimple(o->fc, 0xc);
        }
        break;
    case 9:
        if (o->f31b6 == 0) {
            o->f31b0 = 1;
            n = 10;
            while (DWC_RequestSuspendMatchAsync(1, WfcLink_OnSuspendMatch, 0) == 0 && n-- != 0) {
                OS_Sleep(100);
            }
        }
        break;
    case 10:
        if (o->f31b6 == 0) {
            o->f31b0 = 0;
            n = 10;
            while (DWC_RequestSuspendMatchAsync(0, WfcLink_OnSuspendMatch, 0) == 0 && n-- != 0) {
                OS_Sleep(100);
            }
        }
        break;
    case 11:
        if (o->f31b6 == 0) {
            DWC_CloseAllConnectionsHard();
            if (NetSession_IsJoined(o->f4)) {
                idx = NetSession_GetLocalPlayer(o->f4);
                bit = 1 << idx;
                o->f3340 &= ~bit;
                if (NetSession_GetPlayerMask(o->f4) & bit) {
                    if (NetSession_IsJoined(o->f4) && NetSession_GetLocalPlayer(o->f4) == idx) {
                        NetSession_Leave(o->f4);
                    } else {
                        UnkNode_02043be4 *p;
                        u8 i8;
                        NetSession_RemovePlayer(o->f4, idx);
                        i8 = idx;
                        p = o->f3360[i8];
                        if (p != 0) {
                            do {
                                o->f3360[i8] = (UnkNode_02043be4 *)p->next[i8];
                                p->f10 &= ~(1 << i8);
                                if (*(volatile u16 *)&p->f10 == 0) {
                                    NetPacketHeap_Free(o->f3194, p);
                                }
                                p = o->f3360[i8];
                            } while (p != 0);
                        }
                        NetHeap_Free(o->f8, o->f3320[idx]);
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
