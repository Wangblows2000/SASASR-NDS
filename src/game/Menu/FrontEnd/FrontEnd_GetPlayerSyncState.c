/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_IsPlayerActive();

s32 FrontEnd_GetPlayerSyncState(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetSession(*(u32 *)data_027e018c);
    s32 t1 = NetSession_IsPlayerActive(t0, p1);
    if (t1 != 0) {
        s32 v2 = t1;
        if ((u32)(s32)p1 < (u32)4) {
            v2 = *(u32 *)((u8 *)((s32)p0 + ((s32)p1 * 0xc)) + 0x928);
        } else {
            v2 = 0;
        }
        return (0x7f & *(u8 *)((u8 *)v2 + (s32)p1));
    }
    return 0;
}

#pragma thumb reset
