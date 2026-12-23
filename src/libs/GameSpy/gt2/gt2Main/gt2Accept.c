/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2AcceptConnection();

void gt2Accept(void) {
    gti2AcceptConnection();
}

#pragma thumb reset
