/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FreeHead();
s32 FreeTail();

void NNS_FndFreeToFrmHeap(s32 p0, s32 p1) {
    if ((1 & (s32)p1) != 0) {
        FreeHead(p0);
    }
    if ((2 & (s32)p1) != 0) {
        FreeTail(p0);
    }
}

#pragma thumb reset
