/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetManager_ClearDwcInitResult(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x2c) = 0;
}

#pragma thumb reset
