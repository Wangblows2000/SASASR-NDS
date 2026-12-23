/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void GameData_ClearWfcDataDirty(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x1412) = 0;
}

#pragma thumb reset
