/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableIrqMask();
extern u8 sHeap_util_heap[];
s32 NNS_FndAllocFromExpHeapEx();
s32 OS_Terminate();
s32 OS_EnableIrqMask();

s32 DWCUtilHeap_AllocRaw(s32 p0, s32 p1) {
    s32 t0 = OS_DisableIrqMask(1);
    s32 t1 = NNS_FndAllocFromExpHeapEx(*(u32 *)sHeap_util_heap, p0, p1);
    if (t1 == 0) {
        OS_Terminate();
    }
    OS_EnableIrqMask(t0);
    return t1;
}

#pragma thumb reset
