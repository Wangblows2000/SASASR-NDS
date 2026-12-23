/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dSetCellAnimationSpeed();
s32 NNS_G2dSetCellAnimationCurrentFrame();

void AnimatedSprite_SetFrame(u8 *p0, s32 p1) {
    NNS_G2dSetCellAnimationSpeed((*(u32 *)((u8 *)p0 + 0x44) + 0x8), 0);
    NNS_G2dSetCellAnimationCurrentFrame((*(u32 *)((u8 *)p0 + 0x44) + 0x8), ((u32)((s32)p1 << 0x10) >> 0x10));
}

#pragma thumb reset
