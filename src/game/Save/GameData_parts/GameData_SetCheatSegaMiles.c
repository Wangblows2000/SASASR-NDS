#include <nitro/types.h>
#include "game/Save/GameData.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void GameData_SetCheatSegaMiles(s32 p0) {
    *(u32 *)((u8 *)((s32)p0 + (0x18 * *(u8 *)((u8 *)p0 + 0x1484))) + 0x20) = 0xf423f;
    *(u8 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0x1484) * 0x18)) + 0x1c) = 2;
}

#pragma thumb reset
