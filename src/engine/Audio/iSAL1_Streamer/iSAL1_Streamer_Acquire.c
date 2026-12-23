/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Acquire(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x7c) != 0) {
        return 0x11;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    return 0;
}

#pragma thumb reset
