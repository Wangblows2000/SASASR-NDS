/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_ClearDwcInitResult();

void ScriptNet_ClearDwcInitResult(void) {
    NetManager_ClearDwcInitResult(*(u32 *)data_027e018c);
}

#pragma thumb reset
