/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_FndFinalizeHeap();

void NNS_FndDestroyFrmHeap(void) {
    NNSi_FndFinalizeHeap();
}

#pragma thumb reset
