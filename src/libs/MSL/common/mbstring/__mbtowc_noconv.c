/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 __mbtowc_noconv(u8 *p0, u8 *p1, s32 p2) {
    if ((s32)p1 == 0) {
        return 0;
    }
    if ((s32)p2 == 0) {
        return -1;
    }
    if ((s32)p0 != 0) {
        *(u16 *)p0 = *(u8 *)p1;
    }
    if (*(u8 *)p1 == 0) {
        return 0;
    }
    return 1;
}

#pragma thumb reset
