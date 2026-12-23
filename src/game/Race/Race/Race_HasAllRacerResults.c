/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_GetPlayerMask();

s32 Race_HasAllRacerResults(s32 p0) {
    NetManager_GetSession(*(u32 *)data_027e018c);
    s32 t0 = NetSession_GetPlayerMask();
    if ((t0 & ~*(u32 *)((u8 *)p0 + 0x7ac)) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
