/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_GetLocalPlayer();

void FrontEnd_SetSyncState(s32 p0, s32 p1) {
    NetManager_GetSession(*(u32 *)data_027e018c);
    s32 t0 = NetSession_GetLocalPlayer();
    s32 v1;
    if ((u32)t0 < (u32)4) {
        v1 = *(u32 *)((u8 *)((s32)p0 + (t0 * 0xc)) + 0x928);
    } else {
        v1 = 0;
    }
    *(u8 *)((u8 *)v1 + t0) = (0x7f & (s32)p1);
    *(u8 *)((u8 *)v1 + 0x4) = 0;
    *(u8 *)((u8 *)p0 + 0x794) = 0;
    *(u32 *)((u8 *)p0 + 0x790) = 0;
}

#pragma thumb reset
