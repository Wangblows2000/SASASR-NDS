/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_Stop();
s32 NetManager_IsStopped();

void ScriptNet_CancelSingleCardStart(void) {
    NetManager_Stop(*(u32 *)data_027e018c);
    NetManager_IsStopped(*(u32 *)data_027e018c, 1);
}

#pragma thumb reset
