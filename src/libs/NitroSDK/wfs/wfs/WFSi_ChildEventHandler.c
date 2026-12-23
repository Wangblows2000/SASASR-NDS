#include <nitro/types.h>

#pragma thumb on

void WFS_EndChildContext(u32);
void WFSi_StartChildContext(u32, u32);
void WFS_CallChildConnectHook(u32, u32);
void WFS_CallChildDisconnectHook(u32, u32);
void WFS_CallChildPacketSendHook(u32, u32);
void WFS_CallChildPacketRecvHook(u32, u32);

void WFSi_ChildEventHandler(u32 a, u32 code, u32 b) {
    switch (code) {
    case 0:
        WFS_EndChildContext(a);
        return;
    case 1:
        WFSi_StartChildContext(a, b);
        return;
    case 2:
        WFS_CallChildConnectHook(a, b);
        return;
    case 3:
        WFS_CallChildDisconnectHook(a, b);
        return;
    case 4:
        WFS_CallChildPacketSendHook(a, b);
        return;
    case 5:
        WFS_CallChildPacketRecvHook(a, b);
        return;
    }
}

#pragma thumb reset
