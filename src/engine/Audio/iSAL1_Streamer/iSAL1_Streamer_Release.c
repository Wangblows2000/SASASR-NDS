/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Release(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 == 0) {
        return 0x12;
    }
    if (t0 != 1) {
        return 0x14;
    }
    *(u32 *)((u8 *)p0 + 0x34) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    return 0;
}

#pragma thumb reset
