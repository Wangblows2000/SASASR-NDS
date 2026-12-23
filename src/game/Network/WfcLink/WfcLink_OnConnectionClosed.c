#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

extern UnkStruct_wlsingleton sWfcLinkState;
BOOL WfcLink_PollError(UnkStruct_wlobj *p);
u32 NetSession_GetPlayerMask(u32 h);
BOOL NetSession_IsJoined(u32 h);
u32 NetSession_GetLocalPlayer(u32 h);
void NetSession_Leave(u32 h);
void NetSession_RemovePlayer(u32 h, u8 aid);
void NetPacketHeap_Free(void *heap, void *ptr);
void NetHeap_Free(u32 heap, u32 ptr);
s32 DWC_GetNumConnectionHost(void);
void DWC_CloseAllConnectionsHard(void);

static inline void FreePeers(UnkStruct_wlobj *p, u8 aid) {
    UnkStruct_wlpeer *e = p->f3360[aid];
    if (e) {
        UnkStruct_wlpeer **head = (UnkStruct_wlpeer **)((u8 *)p + aid * 4 + 0x3360);
        do {
            *head = e->next[aid];
            e->f10 &= ~(1 << aid);
            if (*(volatile u16 *)&e->f10 == 0) {
                NetPacketHeap_Free(p->sub, e);
            }
        } while ((e = *head) != 0);
    }
}

void WfcLink_OnConnectionClosed(s32 err, u32 a, u32 b, u16 aid) {
    UnkStruct_wlobj *p = sWfcLinkState.f4;
    s32 bit;
    if (err) {
        WfcLink_PollError(p);
        return;
    }
    bit = 1 << aid;
    p->f3340 &= ~bit;
    if (NetSession_GetPlayerMask(p->h) & bit) {
        if (NetSession_IsJoined(p->h) && aid == NetSession_GetLocalPlayer(p->h)) {
            NetSession_Leave(p->h);
        } else {
            NetSession_RemovePlayer(p->h, aid);
            FreePeers(p, aid);
            NetHeap_Free(p->f8, p->f3320[aid]);
            p->f3320[aid] = 0;
        }
    }
    if (b && !a) {
        if (DWC_GetNumConnectionHost() > 1) {
            DWC_CloseAllConnectionsHard();
        }
    }
}

#pragma thumb reset
