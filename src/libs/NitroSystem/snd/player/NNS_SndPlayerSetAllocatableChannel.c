/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126824[];

void NNS_SndPlayerSetAllocatableChannel(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_02126824 + ((s32)p0 * 0x24)) = p1;
}

#pragma thumb reset
