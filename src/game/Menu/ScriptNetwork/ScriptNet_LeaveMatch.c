/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetLinkType();
s32 NetManager_GetWfcLink();
s32 WfcLink_RequestLeaveMatch();

void ScriptNet_LeaveMatch(void) {
    s32 t0 = NetManager_GetLinkType(*(u32 *)data_027e018c);
    if (t0 == 3) {
        NetManager_GetWfcLink(*(u32 *)data_027e018c);
        WfcLink_RequestLeaveMatch();
    }
}

#pragma thumb reset
