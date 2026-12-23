/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_GetLocalPlayer();
extern u8 gFrontEnd[];
s32 FrontEnd_GetPlayerData();

void ScriptNet_SetVoted(s32 p0, u8 *p1) {
    NetManager_GetSession(*(u32 *)data_027e018c);
    s32 t0 = NetSession_GetLocalPlayer();
    s32 t1 = FrontEnd_GetPlayerData(*(u32 *)gFrontEnd, t0, 1);
    if (t1 != 0) {
        s32 t2 = *(u8 *)((u8 *)t1 + 0xa);
        if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
            *(u8 *)((u8 *)t1 + 0xa) = (t2 & ~4);
            return;
        }
        *(u8 *)((u8 *)t1 + 0xa) = (4 | t2);
    }
}

#pragma thumb reset
