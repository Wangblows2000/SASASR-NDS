/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Channel_Reset();

void iSAL1_Channel_DS_Reset(s32 p0) {
    iSAL1_Channel_Reset();
    *(u16 *)((u8 *)p0 + 0x96) = 0x40;
    *(u16 *)((u8 *)p0 + 0x98) = 0x64;
}

#pragma thumb reset
