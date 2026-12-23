/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dBindAnimCtrl();
s32 ApplyCurrentAnimResult_();

void NNS_G2dSetCellAnimationSequence(s32 p0) {
    NNS_G2dBindAnimCtrl();
    ApplyCurrentAnimResult_(p0);
}

#pragma thumb reset
