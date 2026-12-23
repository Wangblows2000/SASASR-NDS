#include <w12/sock.h>

#pragma thumb on

void WFS_EndParentContext(u32);
void WFS_CallParentConnectHook(u32, u32);
void WFS_CallParentDisconnectHook(u32, u32);
void WFS_CallParentPacketSendHook(u32, u32);
void WFS_CallParentPacketRecvHook(u32, u32);

void WFSi_ParentEventHandler(u32 a, u32 code, u32 b) {
    switch (code) {
    case 0:
        WFS_EndParentContext(a);
        return;
    case 1:
        sWFSiWork.unk0 = 2;
        if (sWFSiWork.cb != NULL) {
            sWFSiWork.cb(0);
        }
        return;
    case 2:
        WFS_CallParentConnectHook(a, b);
        return;
    case 3:
        WFS_CallParentDisconnectHook(a, b);
        return;
    case 4:
        WFS_CallParentPacketSendHook(a, b);
        return;
    case 5:
        gWfsPacketReceived = 1;
        WFS_CallParentPacketRecvHook(a, b);
        return;
    }
}

#pragma thumb reset
