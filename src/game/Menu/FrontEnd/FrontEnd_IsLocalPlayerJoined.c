/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_IsJoined();

s32 FrontEnd_IsLocalPlayerJoined(void) {
    s32 t0 = NetManager_GetSession(*(u32 *)data_027e018c);
    if (t0 != 0) {
        NetManager_GetSession(*(u32 *)data_027e018c);
        s32 t1 = NetSession_IsJoined();
        return t1;
    }
    return 0;
}

#pragma thumb reset
