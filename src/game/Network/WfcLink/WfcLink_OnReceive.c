#include <w12/wl.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    UnkStruct_wl *wl;
} UnkStruct_02117838;

extern UnkStruct_02117838 sWfcLinkState;
void NetSession_ReceivePacket(UnkStruct_wlsub *, u32, u32);

void WfcLink_OnReceive(u32 n, u32 a, u32 b) {
    UnkStruct_wl *o = sWfcLinkState.wl;
    *(u32 *)((u8 *)o + 0x3340) |= 1 << n;
    NetSession_ReceivePacket(o->h, a, b);
    WfcLink_PollError(o);
}

#pragma thumb reset
