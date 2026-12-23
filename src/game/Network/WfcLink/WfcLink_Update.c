#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

static inline u32 OS_VCOUNT(void) { return *(vu32 *)0x02fffc3c; }

s32 NetLink_GetState(UnkStruct_wlobj *p);
void NetSession_SendUpdate(u32 h, UnkStruct_wlobj *p);
void WfcLink_PingNextPeer(UnkStruct_wlobj *p);
BOOL DWC_IsSendableReliable(u8 aid);
BOOL DWC_SendReliable(u8 aid, u32 *data, u32 size);
void WfcLink_CloseTimedOutPeers(UnkStruct_wlobj *p);
void DWC_ProcessFriendsMatch(void);
BOOL WfcLink_PollError(UnkStruct_wlobj *p);
void WfcLink_HandleError(UnkStruct_wlobj *p);

void WfcLink_Update(UnkStruct_wlobj *p) {
    if (NetLink_GetState(p) == 7) {
        UnkStruct_wlpeer *o;
        u32 i;
        if (p->f3334 + 4u <= OS_VCOUNT()) {
            p->f3334 = OS_VCOUNT();
            NetSession_SendUpdate(p->h, p);
        }
        WfcLink_PingNextPeer(p);
        for (i = 0; i < 4; i++) {
            o = p->f3360[i];
            if (o) {
                s32 bit = 1 << i;
                if (!(o->f12 & bit) && (p->f3340 & bit) && DWC_IsSendableReliable(i)) {
                    o->f12 |= bit;
                    p->f3358 = 0;
                    if (!DWC_SendReliable(i, &o->f14, o->f14 >> 16)) {
                        o->f12 &= ~bit;
                    }
                }
            }
        }
        WfcLink_CloseTimedOutPeers(p);
    }
    if (p->f31b3) {
        DWC_ProcessFriendsMatch();
    }
    if (WfcLink_PollError(p)) {
        WfcLink_HandleError(p);
    }
}

#pragma thumb reset
