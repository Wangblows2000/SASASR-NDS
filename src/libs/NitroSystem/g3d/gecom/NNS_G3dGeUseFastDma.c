/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 NNS_G3dGeBuffer[];

void NNS_G3dGeUseFastDma(s32 p0) {
    *(u32 *)((u8 *)NNS_G3dGeBuffer + 0x8) = p0;
}

#pragma thumb reset
