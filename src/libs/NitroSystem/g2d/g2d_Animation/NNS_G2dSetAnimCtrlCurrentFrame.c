/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SetAnimCtrlCurrentFrameImpl_();

s32 NNS_G2dSetAnimCtrlCurrentFrame(u8 *p0) {
    s32 t0 = SetAnimCtrlCurrentFrameImpl_();
    if (t0 != 0) {
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    return t0;
}

#pragma thumb reset
