/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2CheckTimeout();
s32 gti2CheckKeepAlive();
s32 gti2SendRetries();
s32 gti2CheckPendingAck();

s32 gti2ConnectionThink(s32 p0, s32 p1) {
    s32 t0 = gti2CheckTimeout();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = gti2CheckKeepAlive(p0, p1);
    if (t1 == 0) {
        return 0;
    }
    s32 t2 = gti2SendRetries(p0, p1);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = gti2CheckPendingAck(p0, p1);
    if (t3 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
