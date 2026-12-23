/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dSetRndCoreImageProxy();

void NNS_G2dSetRendererImageProxy(void) {
    NNS_G2dSetRndCoreImageProxy();
}

#pragma thumb reset
