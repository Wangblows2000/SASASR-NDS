/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dDrawCellAnimation();

void AnimatedSprite_DrawCell(u8 *p0) {
    NNS_G2dDrawCellAnimation((*(u32 *)((u8 *)p0 + 0x44) + 0x8));
}

#pragma thumb reset
