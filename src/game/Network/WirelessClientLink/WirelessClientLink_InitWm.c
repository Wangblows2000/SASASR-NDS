#include <nitro/types.h>
#include <w55/wlerr.h>

#pragma thumb on

void WirelessClientLink_OnWmInitialized(void);
u32 WM_Initialize(u32 a, void (*cb)(void), s32 b);
void NetLink_WaitCallback(UnkStruct_wlchild *p, s32 a);
void WfsShare_OnChildLinkReady(u32 a);

BOOL WirelessClientLink_InitWm(UnkStruct_wlchild *p) {
    u32 r;
    p->f3f12 = 0;
    p->f3f13 = 0;
    p->f10 = 2;
    r = WM_Initialize(p->f31ac, WirelessClientLink_OnWmInitialized, 2);
    if (r != 2) {
        LatchError(p, r);
        p->f10 = 1;
        NetEventQueue_PushSimple(p->fc, 0);
        return FALSE;
    }
    NetLink_WaitCallback(p, 1);
    if (p->f31a8) {
        p->f10 = 1;
        NetEventQueue_PushSimple(p->fc, 0);
        return FALSE;
    }
    if (p->f3190) {
        WfsShare_OnChildLinkReady(p->f3190);
    }
    p->f3f16 = 1;
    return TRUE;
}

#pragma thumb reset
