/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetLinkType();
s32 NetManager_GetSession();
s32 NetSession_Reset();
s32 NetManager_StartClientLink();
s32 ScriptVariant_SetInt();

void ScriptNet_StartWirelessGuest(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetLinkType(*(u32 *)data_027e018c);
    if (t0 == 0) {
        NetManager_GetSession(*(u32 *)data_027e018c);
        NetSession_Reset();
        s32 t1 = NetManager_StartClientLink(*(u32 *)data_027e018c);
        if (t1 != 0) {
            ScriptVariant_SetInt(((u8 *)p1 + 0x14), 1);
            return;
        }
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
