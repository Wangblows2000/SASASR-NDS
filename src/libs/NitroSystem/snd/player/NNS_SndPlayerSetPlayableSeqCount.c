/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126820[];

void NNS_SndPlayerSetPlayableSeqCount(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_02126820 + ((s32)p0 * 0x24)) = ((u32)((s32)p1 << 0x10) >> 0x10);
}

#pragma thumb reset
