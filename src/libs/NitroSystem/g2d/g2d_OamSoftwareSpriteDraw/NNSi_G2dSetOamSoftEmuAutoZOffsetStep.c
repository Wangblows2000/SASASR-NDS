/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 zOffsetStep_[];

void NNSi_G2dSetOamSoftEmuAutoZOffsetStep(s32 p0) {
    *(u32 *)zOffsetStep_ = p0;
}

#pragma thumb reset
