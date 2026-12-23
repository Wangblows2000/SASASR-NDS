/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossState[];

s32 AOSS_GetError(void) {
    return *(u32 *)((u8 *)sAossState + 0x10);
}

#pragma thumb reset
