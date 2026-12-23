/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetWfcLink();
s32 WfcLink_RequestUpdateServers();

void ScriptNet_UpdateFriendServer(void) {
    s32 t0 = *(u32 *)data_027e018c;
    if (t0 != 0) {
        s32 t1 = NetManager_GetWfcLink(t0);
        if (t1 != 0) {
            NetManager_GetWfcLink(*(u32 *)data_027e018c);
            WfcLink_RequestUpdateServers();
        }
    }
}

#pragma thumb reset
