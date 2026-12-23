/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MI_SetWramBank(s32 p0) {
    *(volatile u8 *)0x4000247 = p0;
}

#pragma thumb reset
