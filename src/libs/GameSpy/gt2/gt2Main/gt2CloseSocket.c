/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gt2CloseAllConnectionsHard();
s32 gti2CloseSocket();

void gt2CloseSocket(s32 p0) {
    gt2CloseAllConnectionsHard();
    gti2CloseSocket(p0);
}

#pragma thumb reset
