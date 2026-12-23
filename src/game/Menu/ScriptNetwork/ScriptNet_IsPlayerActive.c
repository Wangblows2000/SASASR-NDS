/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_IsPlayerActive();
s32 ScriptVariant_SetInt();

void ScriptNet_IsPlayerActive(s32 p0, u8 *p1) {
    s32 t0 = NetManager_GetSession(*(u32 *)data_027e018c);
    if (t0 != 0) {
        s32 t1 = NetManager_GetSession(*(u32 *)data_027e018c);
        s32 t2 = NetSession_IsPlayerActive(t1, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
        if (t2 != 0) {
            ScriptVariant_SetInt(((u8 *)p1 + 0x14), 1);
            return;
        }
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
