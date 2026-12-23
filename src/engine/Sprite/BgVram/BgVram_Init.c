/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sBgVramMain[];
s32 BgVramHeap_Init();
extern u8 sBgVramSub[];

void BgVram_Init(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        BgVramHeap_Init(sBgVramMain);
    }
    if ((2 & (s32)p0) != 0) {
        BgVramHeap_Init(sBgVramSub, p1);
    }
}

#pragma thumb reset
