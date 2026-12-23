/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SendPing();

void gt2Ping(void) {
    gti2SendPing();
}

#pragma thumb reset
