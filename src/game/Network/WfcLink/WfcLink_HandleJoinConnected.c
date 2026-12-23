#include <w12/wl.h>

#pragma thumb on

void DWC_GetLastErrorEx(u32 *, u32 *);
void DWC_ClearError(void);
void NetEventQueue_PushSimple(u32, u32);

void WfcLink_HandleJoinConnected(UnkStruct_wl *o, BOOL a, BOOL b, BOOL c, BOOL d) {
    u32 x;
    u32 y;
    u32 prev;
    u32 cur;
    u32 bits;
    u32 i;
    DWC_GetLastErrorEx(&x, &y);
    if (y == 1 || (!a && d && !c && b)) {
        DWC_ClearError();
        NetEventQueue_PushSimple(o->unkc, 5);
        o->state = 4;
        return;
    }
    if (a) {
        WfcLink_PollError(o);
        return;
    }
    if (b && c) {
        o->state = 4;
        return;
    }
    if (!b) {
        if (c) {
            o->state = 7;
            WfcLink_AddPeer(o, DWC_GetMyAID());
        }
        prev = NetSession_GetPlayerMask(o->h);
        cur = DWC_GetAIDBitmap();
        bits = cur & (prev ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & bits) {
                WfcLink_AddPeer(o, i);
            }
        }
        o->h->unkd8 = DWC_GetGroupID();
    }
}

#pragma thumb reset
