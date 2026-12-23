/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dSetRndCoreFlipMode();

void NNS_G2dSetRendererFlipMode(void) {
    NNS_G2dSetRndCoreFlipMode();
}

#pragma thumb reset
