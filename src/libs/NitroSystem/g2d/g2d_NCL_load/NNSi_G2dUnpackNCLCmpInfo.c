/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NNSi_G2dUnpackNCLCmpInfo(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + (s32)p0);
}

#pragma thumb reset
