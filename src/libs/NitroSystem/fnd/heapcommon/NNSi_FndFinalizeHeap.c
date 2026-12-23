/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FindListContainHeap();
s32 NNS_FndRemoveListObject();

void NNSi_FndFinalizeHeap(s32 p0) {
    s32 t0 = FindListContainHeap();
    NNS_FndRemoveListObject(t0, p0);
}

#pragma thumb reset
