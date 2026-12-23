/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gt2CloseAllConnectionsHard();
s32 gti2SocketErrorCallback();
s32 gti2CloseSocket();

void gti2SocketError(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x18) == 0) {
        *(u32 *)((u8 *)p0 + 0x18) = 1;
        gt2CloseAllConnectionsHard(p0, 1);
        s32 t0 = gti2SocketErrorCallback(p0);
        if (t0 != 0) {
            gti2CloseSocket(p0);
        }
    }
}

#pragma thumb reset
