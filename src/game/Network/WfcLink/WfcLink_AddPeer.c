#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

void WfcLink_OnReceive(void);
void WfcLink_OnSent(void);
void WfcLink_OnReceiveTimeout(void);
void WfcLink_OnConnectionClosed(void);
void WfcLink_OnPing(void);
u32 DWC_GetMyAID(void);
void DWC_SetUserRecvCallback(void (*cb)(void), u32 a);
void DWC_SetUserSendCallback(void (*cb)(void), u32 a);
void DWC_SetUserRecvTimeoutCallback(void (*cb)(void), u32 a);
void DWC_SetConnectionClosedCallback(void (*cb)(void), u32 a);
void DWC_SetUserPingCallback(void (*cb)(void), u32 a);
BOOL WfcLink_PollError(UnkStruct_wlobj *p);
void NetSession_Join(u32 h, u8 aid);
u32 NetHeap_Alloc(u32 heap, u32 size, u16 tag);
void DWC_SetRecvBuffer(u8 aid, u32 buf, u32 size);
void DWC_SetRecvTimeoutTime(u8 aid, u32 t);
void NetSession_AddPlayer(u32 h, u8 aid);

void WfcLink_AddPeer(UnkStruct_wlobj *p, u32 aid) {
    if (aid == DWC_GetMyAID()) {
        u32 i;
        DWC_SetUserRecvCallback(WfcLink_OnReceive, 0);
        DWC_SetUserSendCallback(WfcLink_OnSent, 0);
        DWC_SetUserRecvTimeoutCallback(WfcLink_OnReceiveTimeout, 0);
        DWC_SetConnectionClosedCallback(WfcLink_OnConnectionClosed, 0);
        DWC_SetUserPingCallback(WfcLink_OnPing, 0);
        WfcLink_PollError(p);
        for (i = 0; i < 4; i++) {
            p->f3348[i] = 0;
        }
        p->f3340 = 0;
        NetSession_Join(p->h, aid);
    } else {
        p->f3320[aid] = NetHeap_Alloc(p->f8, 0x400, aid + 0x32);
        DWC_SetRecvBuffer(aid, p->f3320[aid], 0x400);
        DWC_SetRecvTimeoutTime(aid, 10000);
        WfcLink_PollError(p);
        NetSession_AddPlayer(p->h, aid);
    }
}

#pragma thumb reset
