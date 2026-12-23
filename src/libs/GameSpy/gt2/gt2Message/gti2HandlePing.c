/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SendPong();

void gti2HandlePing(void) {
    gti2SendPong();
}

#pragma thumb reset
