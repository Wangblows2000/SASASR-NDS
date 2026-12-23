/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetBattleMode_OnNetRacerFinished(s32 p0, s32 p1, u8 *p2) {
    if (*(u32 *)((u8 *)p2 + 0x14) != 0) {
        if (*(u8 *)((u8 *)p1 + 0xace) == 0) {
            *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p1 + 0x69c) << 2)) + 0x10) = 0;
        }
    }
}

#pragma thumb reset
