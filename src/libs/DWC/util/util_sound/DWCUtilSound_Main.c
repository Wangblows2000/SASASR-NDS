/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndMain();

void DWCUtilSound_Main(void) {
    NNS_SndMain();
}

#pragma thumb reset
