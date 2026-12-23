/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndHeapClear();
s32 NNS_FndDestroyFrmHeap();

void NNS_SndHeapDestroy(u8 *p0) {
    NNS_SndHeapClear();
    NNS_FndDestroyFrmHeap(*(u32 *)p0);
}

#pragma thumb reset
