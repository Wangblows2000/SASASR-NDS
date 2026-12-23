/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2ReceiveMessages();
s32 gti2SocketConnectionsThink();
s32 gti2FreeClosedConnections();

void gt2Think(s32 p0) {
    s32 t0 = gti2ReceiveMessages();
    if (t0 != 0) {
        s32 t1 = gti2SocketConnectionsThink(p0);
        if (t1 != 0) {
            gti2FreeClosedConnections(p0);
        }
    }
}

#pragma thumb reset
