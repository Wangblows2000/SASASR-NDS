/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2CloseConnection();

void gt2CloseConnectionHard(s32 p0) {
    gti2CloseConnection(p0, 1);
}

#pragma thumb reset
