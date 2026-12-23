/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GetUnpackedAnimBankImpl_();

void NNS_G2dGetUnpackedAnimBank(void) {
    GetUnpackedAnimBankImpl_();
}

#pragma thumb reset
