/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dResetAnimCtrlState();
s32 ApplyCurrentAnimResult_();

void NNS_G2dRestartCellAnimation(u8 *p0) {
    NNS_G2dResetAnimCtrlState();
    *(u32 *)((u8 *)p0 + 0xc) = 1;
    ApplyCurrentAnimResult_(p0);
}

#pragma thumb reset
