/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Open(u8 *p0, s32 p1) {
    if (*(u32 *)((u8 *)p0 + 0x7c) != 1) {
        return 1;
    }
    if ((s32)p1 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)p1 + 0x57) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
