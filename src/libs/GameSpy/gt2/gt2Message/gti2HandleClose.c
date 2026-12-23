/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SendClosed();
s32 gti2ConnectionError();

s32 gti2HandleClose(u8 *p0) {
    s32 t0 = gti2SendClosed();
    if (t0 == 0) {
        return 0;
    }
    s32 v1 = 0;
    if (*(u32 *)((u8 *)p0 + 0xc) != 6) {
        v1 = 1;
    }
    s32 t2 = gti2ConnectionError(p0, 2, v1);
    if (t2 == 0) {
        return 0;
    }
    return 1;
}

#pragma thumb reset
