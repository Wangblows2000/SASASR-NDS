/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetSession();
s32 NetSession_Reset();
s32 NetManager_ClearEvents();

void ScriptNet_ResetSession(void) {
    NetManager_GetSession(*(u32 *)data_027e018c);
    NetSession_Reset();
    NetManager_ClearEvents(*(u32 *)data_027e018c);
}

#pragma thumb reset
