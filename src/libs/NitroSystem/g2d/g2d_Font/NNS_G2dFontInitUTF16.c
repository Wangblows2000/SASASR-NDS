/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_G2dGetUnpackedFont();
void NNSi_G2dSplitCharUTF16();

void NNS_G2dFontInitUTF16(u8 *p0, s32 p1) {
    NNSi_G2dGetUnpackedFont(p1, p0);
    *(u32 *)((u8 *)p0 + 0x4) = (u32)NNSi_G2dSplitCharUTF16;
}

#pragma thumb reset
