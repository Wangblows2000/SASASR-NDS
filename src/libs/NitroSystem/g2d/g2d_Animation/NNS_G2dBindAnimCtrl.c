/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dResetAnimCtrlState();

void NNS_G2dBindAnimCtrl(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x1c) = p1;
    NNS_G2dResetAnimCtrlState(p0, p1);
}

#pragma thumb reset
