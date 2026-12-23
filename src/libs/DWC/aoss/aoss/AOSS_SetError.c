/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossState[];

void AOSS_SetError(s32 p0) {
    *(u32 *)((u8 *)sAossState + 0x10) = p0;
}

#pragma thumb reset
