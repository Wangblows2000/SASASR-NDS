/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2RejectConnection();

void gt2Reject(void) {
    gti2RejectConnection();
}

#pragma thumb reset
