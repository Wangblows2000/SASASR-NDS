/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableIrqMask();
extern u8 sHeap_util_heap[];
s32 NNS_FndFreeToExpHeap();
s32 OS_EnableIrqMask();

void DWCUtilHeap_Free(s32 p0) {
    s32 t0 = OS_DisableIrqMask(1);
    if ((s32)p0 != 0) {
        NNS_FndFreeToExpHeap(*(u32 *)sHeap_util_heap, p0);
        OS_EnableIrqMask(t0);
    }
}

#pragma thumb reset
