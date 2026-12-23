/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void iSAL1_Channel_Reset(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x80) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    *(u32 *)((u8 *)p0 + 0x34) = 0;
    *(u32 *)((u8 *)p0 + 0x88) = 0;
    *(u8 *)((u8 *)p0 + 0x84) = 0;
}

#pragma thumb reset
