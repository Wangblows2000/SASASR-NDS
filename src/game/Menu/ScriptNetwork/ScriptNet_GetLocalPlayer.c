/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_GetLocalPlayer();
s32 ScriptVariant_SetUlong();
s32 ScriptVariant_SetInt();

void ScriptNet_GetLocalPlayer(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetSession(*(u32 *)data_027e018c);
    if (t0 != 0) {
        NetManager_GetSession(*(u32 *)data_027e018c);
        s32 t1 = NetSession_GetLocalPlayer();
        ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t1);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
