/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sHeap_util_heap[];
s32 NNS_FndDestroyExpHeap();

void DWCUtilHeap_Shutdown(void) {
    NNS_FndDestroyExpHeap(*(u32 *)sHeap_util_heap);
    *(u32 *)sHeap_util_heap = 0;
}

#pragma thumb reset
