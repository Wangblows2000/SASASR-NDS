/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_GfdAllocLnkVramAligned();

void NNSi_GfdAllocLnkVram(s32 p0, s32 p1, s32 p2, s32 p3) {
    NNSi_GfdAllocLnkVramAligned(p0, p1, p2, p3, 0);
}

#pragma thumb reset
