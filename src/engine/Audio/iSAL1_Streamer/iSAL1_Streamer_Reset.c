#include <nitro/types.h>

#pragma thumb on

void iSAL1_Streamer_Reset(u8 *o) {
    *(s32 *)(o + 0x80) = 0;
    *(s32 *)(o + 0x84) = 0;
    *(s32 *)(o + 0x7c) = 0;
    *(u8 *)(o + 0x88) = 0;
}

#pragma thumb reset
