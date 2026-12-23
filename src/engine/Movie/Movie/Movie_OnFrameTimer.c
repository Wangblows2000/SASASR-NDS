/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMovie[];

void Movie_OnFrameTimer(void) {
    *(u32 *)((u8 *)sMovie + 0x18) = 1;
}

#pragma thumb reset
