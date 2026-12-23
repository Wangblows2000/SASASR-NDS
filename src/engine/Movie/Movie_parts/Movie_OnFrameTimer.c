#include <nitro/types.h>
#include "engine/Movie/Movie.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void Movie_OnFrameTimer(void) {
    *(u32 *)((u8 *)((u8 *)&sMovie) + 0x18) = 1;
}

#pragma thumb reset
