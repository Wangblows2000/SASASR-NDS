/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
void ScriptNet_OnEvent();
s32 NetManager_DispatchEvents();

void ScriptNet_DispatchEvents(void) {
    NetManager_DispatchEvents(*(u32 *)data_027e018c, 0, (u32)ScriptNet_OnEvent);
}

#pragma thumb reset
