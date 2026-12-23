/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NNS_G2dUnpackBGNCG(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x14) = (*(u32 *)((u8 *)p0 + 0x14) + (s32)p0);
}

#pragma thumb reset
