/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_G2dSrtcInitControl();
s32 NNS_G2dInitAnimCtrl();
s32 NNS_G2dSetCellAnimationSequence();

void NNS_G2dInitCellAnimation(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x38) = -1;
    *(u32 *)((u8 *)p0 + 0x34) = p2;
    NNSi_G2dSrtcInitControl(((u8 *)p0 + 0x3c), 1);
    NNS_G2dInitAnimCtrl(p0);
    NNS_G2dSetCellAnimationSequence(p0, p1);
}

#pragma thumb reset
