#include <w12/wl.h>

#pragma thumb on

void WfcLink_HandleHostConnected(UnkStruct_wl *o, BOOL a, BOOL b, BOOL c) {
    u32 prev;
    u32 cur;
    u32 bits;
    u32 i;
    if (a) {
        WfcLink_PollError(o);
        return;
    }
    if (b && c) {
        o->state = 4;
        return;
    }
    if (!b) {
        WfcLink_AddPeer(o, DWC_GetMyAID());
        prev = NetSession_GetPlayerMask(o->h);
        cur = DWC_GetAIDBitmap();
        bits = cur & (prev ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & bits) {
                WfcLink_AddPeer(o, i);
            }
        }
        o->h->unkd8 = DWC_GetGroupID();
        o->state = 7;
    }
}

#pragma thumb reset
