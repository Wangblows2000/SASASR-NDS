/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sBgVramMain[];
s32 BgVramHeap_AllocScreen();
extern u8 sBgVramSub[];

void BgVram_AllocScreen(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        BgVramHeap_AllocScreen(sBgVramMain, p1, 1);
        return;
    }
    BgVramHeap_AllocScreen(sBgVramSub);
}

#pragma thumb reset
