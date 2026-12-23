/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetLinkType();
s32 NetManager_GetClientLink();
s32 WirelessClientLink_RequestDisconnect();

void ScriptNet_LeaveHost(void) {
    s32 t0 = NetManager_GetLinkType(*(u32 *)data_027e018c);
    if (t0 == 2) {
        NetManager_GetClientLink(*(u32 *)data_027e018c);
        WirelessClientLink_RequestDisconnect();
    }
}

#pragma thumb reset
