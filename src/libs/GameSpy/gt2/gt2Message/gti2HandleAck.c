/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2ConnectionCommunicationError();
s32 gti2UShortFromBuffer();
s32 gti2HandleESN();

s32 gti2HandleAck(s32 p0, s32 p1, s32 p2) {
    if ((s32)p2 != 2) {
        s32 t0 = gti2ConnectionCommunicationError();
        if (t0 != 0) {
            return 1;
        }
        return 0;
    }
    s32 t1 = gti2UShortFromBuffer(p1, 0);
    s32 t2 = gti2HandleESN(p0, t1);
    s32 v3 = 0;
    if (t2 != 0) {
        v3 = 1;
    }
    return v3;
}

#pragma thumb reset
