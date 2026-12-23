/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetBattleMode_WriteRacerState(s32 p0, s32 p1, s32 p2) {
    *(u8 *)((u8 *)p1 + 0x3c) = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p2 + 0x69c) << 2)) + 0x10);
}

#pragma thumb reset
