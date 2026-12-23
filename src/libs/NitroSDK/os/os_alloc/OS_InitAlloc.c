#include <nitro/types.h>
#include "w49/alloc.h"

#pragma thumb on

void *OS_InitAlloc(u32 id, W49HeapInfo *info, void *hi, s32 maxHeaps) {
    u32 arraySize;
    u32 enabled = OS_DisableInterrupts();
    s32 i;
    OSiHeapInfo[id] = info;
    arraySize = sizeof(W49HeapDesc) * maxHeaps;
    info->heapArray = (W49HeapDesc *)(info + 1);
    info->numHeaps = maxHeaps;
    for (i = 0; i < info->numHeaps; i++) {
        W49HeapDesc *hd = &info->heapArray[i];
        hd->size = -1;
        hd->allocated = 0;
        hd->free = 0;
    }
    info->currentHeap = -1;
    info->arenaStart = (void *)W49_ROUNDUP32((u8 *)info->heapArray + arraySize);
    hi = (void *)W49_ROUNDDOWN32(hi);
    info->arenaEnd = hi;
    OS_RestoreInterrupts(enabled);
    return info->arenaStart;
}

#pragma thumb reset
