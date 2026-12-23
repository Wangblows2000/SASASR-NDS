/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableIrqMask();
extern u8 sHeap_util_heap[];
s32 NNS_FndFreeToExpHeap();
s32 OS_EnableIrqMask();

void DWCUtilHeap_FreeAndClear(u8 *p0) {
    s32 t0 = OS_DisableIrqMask(1);
    s32 t1 = *(u32 *)p0;
    if (t1 != 0) {
        NNS_FndFreeToExpHeap(*(u32 *)sHeap_util_heap, t1);
        OS_EnableIrqMask(t0);
        *(u32 *)p0 = 0;
    }
}

#pragma thumb reset
