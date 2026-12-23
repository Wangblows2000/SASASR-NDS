/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2ConnectionError();

void gti2ConnectionCommunicationError(s32 p0) {
    gti2ConnectionError(p0, 7, 2);
}

#pragma thumb reset
