/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sBgVramMain[];
s32 BgVramHeap_AllocChar();
extern u8 sBgVramSub[];

void BgVram_AllocChar(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        BgVramHeap_AllocChar(sBgVramMain, p1, 1);
        return;
    }
    BgVramHeap_AllocChar(sBgVramSub);
}

#pragma thumb reset
