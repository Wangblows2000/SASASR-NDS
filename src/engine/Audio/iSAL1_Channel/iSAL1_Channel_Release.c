/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Channel_Release(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 == 0) {
        return 7;
    }
    if (t0 != 1) {
        return 0xc;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    return 0;
}

#pragma thumb reset
