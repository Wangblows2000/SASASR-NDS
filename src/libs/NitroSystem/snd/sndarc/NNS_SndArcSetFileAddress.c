/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCurrent[];

void NNS_SndArcSetFileAddress(s32 p0, s32 p1) {
    *(u32 *)((u8 *)(*(u32 *)(*(u32 *)sCurrent + 0x90) + ((s32)p0 << 4)) + 0x14) = p1;
}

#pragma thumb reset
