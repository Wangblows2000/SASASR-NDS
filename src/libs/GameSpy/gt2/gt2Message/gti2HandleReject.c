/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2ConnectionCommunicationError();
s32 gti2ConnectionClosed();
s32 gti2SendClosed();
s32 gti2ConnectedCallback();

s32 gti2HandleReject(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 1) {
        s32 t1 = gti2ConnectionCommunicationError(p0, t0);
        if (t1 != 0) {
            return 1;
        }
        return 0;
    }
    gti2ConnectionClosed(p0);
    s32 t2 = gti2SendClosed(p0);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = gti2ConnectedCallback(p0, 2, p1, p2);
    if (t3 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
