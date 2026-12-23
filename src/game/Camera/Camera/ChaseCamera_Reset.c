/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ChaseCamera_Reset(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xb0) = 1;
}

#pragma thumb reset
