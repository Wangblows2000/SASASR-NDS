/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NNS_G2dSetPaletteTableValue(s32 p0, s32 p1, s32 p2) {
    *(u16 *)((u8 *)p0 + ((s32)p1 << 1)) = p2;
}

#pragma thumb reset
