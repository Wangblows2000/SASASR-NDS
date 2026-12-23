/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 zOffsetStep_[];

s32 NNSi_G2dGetOamSoftEmuAutoZOffsetStep(void) {
    return *(u32 *)zOffsetStep_;
}

#pragma thumb reset
