/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 currentMtxCachePos_[];
s32 NNSi_G2dGetOamSoftEmuAutoZOffsetStep();
s32 NNSi_G2dSetOamSoftEmuAutoZOffsetFlag();
s32 NNSi_G2dSetOamSoftEmuAutoZOffsetStep();
s32 DrawCellAnimationImpl_();
s32 NNSi_G2dResetOamSoftEmuAutoZOffset();

void NNS_G2dDrawCellAnimation(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)currentMtxCachePos_ + 0x8) + 0x80);
    if (t0 != 0) {
        s32 t1 = NNSi_G2dGetOamSoftEmuAutoZOffsetStep(p0, t0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(1);
        NNSi_G2dSetOamSoftEmuAutoZOffsetStep(*(u32 *)(*(u32 *)((u8 *)currentMtxCachePos_ + 0x8) + 0x80));
        DrawCellAnimationImpl_(p0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(0);
        NNSi_G2dSetOamSoftEmuAutoZOffsetStep(t1);
        NNSi_G2dResetOamSoftEmuAutoZOffset();
        return;
    }
    DrawCellAnimationImpl_();
}

#pragma thumb reset
