/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SendClosed();
s32 gti2ConnectionError();

s32 gti2ConnectionMemoryError(s32 p0) {
    s32 t0 = gti2SendClosed();
    if (t0 != 0) {
        s32 t1 = gti2ConnectionError(p0, 1, 4);
        return t1;
    }
    return 0;
}

#pragma thumb reset
