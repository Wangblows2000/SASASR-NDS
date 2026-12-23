/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetLinkType();
s32 NetManager_GetWfcLink();
s32 WfcLink_GetFriendStatus();
s32 ScriptVariant_SetInt();

void ScriptNet_GetFriendStatus(s32 p0, u8 *p1) {
    s32 t0 = NetManager_GetLinkType(*(u32 *)data_027e018c);
    if (t0 == 3) {
        s32 t1 = NetManager_GetWfcLink(*(u32 *)data_027e018c);
        if (t1 != 0) {
            s32 t2 = NetManager_GetWfcLink(*(u32 *)data_027e018c);
            s32 t3 = WfcLink_GetFriendStatus(t2, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0);
            ScriptVariant_SetInt(((u8 *)p1 + 0x14), t3);
            return;
        }
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
