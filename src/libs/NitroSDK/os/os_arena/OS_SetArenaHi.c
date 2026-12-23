/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OS_SetArenaHi(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((s32)p0 << 2) + 0x2fffdc4) = p1;
}

#pragma thumb reset
