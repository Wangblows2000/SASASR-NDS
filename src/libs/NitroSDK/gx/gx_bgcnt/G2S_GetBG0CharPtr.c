/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G2S_GetBG0CharPtr(void) {
    return ((((s32)(0x3c & *(volatile u16 *)0x4001008) >> 2) << 0xe) + 0x6200000);
}

#pragma thumb reset
