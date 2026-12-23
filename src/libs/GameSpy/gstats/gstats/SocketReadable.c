/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CanReceiveOnSocket();

void SocketReadable(void) {
    CanReceiveOnSocket();
}

#pragma thumb reset
