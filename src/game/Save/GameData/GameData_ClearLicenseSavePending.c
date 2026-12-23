/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void GameData_ClearLicenseSavePending(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x1411) = 0;
}

#pragma thumb reset
