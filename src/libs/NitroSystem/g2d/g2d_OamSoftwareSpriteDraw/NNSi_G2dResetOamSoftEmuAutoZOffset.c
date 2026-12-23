/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 s_pUVFlipCorrectFunc[];

void NNSi_G2dResetOamSoftEmuAutoZOffset(void) {
    *(u32 *)((u8 *)s_pUVFlipCorrectFunc + 0x4) = 0;
}

#pragma thumb reset
