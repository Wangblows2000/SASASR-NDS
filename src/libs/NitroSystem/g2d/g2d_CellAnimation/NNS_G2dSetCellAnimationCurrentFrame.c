/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dSetAnimCtrlCurrentFrame();
s32 ApplyCurrentAnimResult_();

void NNS_G2dSetCellAnimationCurrentFrame(s32 p0) {
    s32 t0 = NNS_G2dSetAnimCtrlCurrentFrame();
    if (t0 != 0) {
        ApplyCurrentAnimResult_(p0);
    }
}

#pragma thumb reset
