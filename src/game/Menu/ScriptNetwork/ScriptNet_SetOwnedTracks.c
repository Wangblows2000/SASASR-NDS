/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_GetLocalPlayer();
extern u8 gFrontEnd[];
s32 FrontEnd_GetPlayerData();
extern u8 gGameData[];
s32 SaveData_GetOwnedTrackBits();

void ScriptNet_SetOwnedTracks(void) {
    NetManager_GetSession(*(u32 *)data_027e018c);
    s32 t0 = NetSession_GetLocalPlayer();
    s32 t1 = FrontEnd_GetPlayerData(*(u32 *)gFrontEnd, t0, 1);
    if (t1 != 0) {
        s32 t2 = SaveData_GetOwnedTrackBits((*(u32 *)gGameData + 0x174), *(u32 *)gGameData);
        *(u8 *)((u8 *)t1 + 0xe) = *(u8 *)t2;
        *(u8 *)((u8 *)t1 + 0xf) = *(u8 *)((u8 *)t2 + 0x1);
        *(u8 *)((u8 *)t1 + 0x10) = *(u8 *)((u8 *)t2 + 0x2);
    }
}

#pragma thumb reset
