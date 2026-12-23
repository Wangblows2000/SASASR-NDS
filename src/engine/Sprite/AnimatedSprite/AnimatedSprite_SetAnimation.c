/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dGetAnimSequenceByIdx();
s32 NNS_G2dSetCellAnimationSpeed();
s32 NNS_G2dSetCellAnimationSequence();
s32 NNS_G2dRestartCellAnimation();

void AnimatedSprite_SetAnimation(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = NNS_G2dGetAnimSequenceByIdx(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x44) + 0x4), ((u32)((s32)p1 << 0x10) >> 0x10));
    if (t0 != 0) {
        s32 t1 = (*(u32 *)((u8 *)p0 + 0x44) + 0x8);
        *(u32 *)((u8 *)p0 + 0x30) = p1;
        NNS_G2dSetCellAnimationSpeed(t1, p2);
        NNS_G2dSetCellAnimationSequence((*(u32 *)((u8 *)p0 + 0x44) + 0x8), t0);
        NNS_G2dRestartCellAnimation((*(u32 *)((u8 *)p0 + 0x44) + 0x8));
    }
}

#pragma thumb reset
