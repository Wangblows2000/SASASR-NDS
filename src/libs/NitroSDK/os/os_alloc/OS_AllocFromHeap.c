#include <nitro/types.h>
#include "w49/alloc.h"

W49Cell *DLAddFront(W49Cell *list, W49Cell *cell);
W49Cell *DLExtract(W49Cell *list, W49Cell *cell);

#pragma thumb on

void *OS_AllocFromHeap(u32 id, s32 heap, s32 size) {
    u32 enabled = OS_DisableInterrupts();
    W49HeapInfo *info = OSiHeapInfo[id];
    W49HeapDesc *hd;
    W49Cell *cell;
    W49Cell *newCell;
    u32 leftover;
    if (!info) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    if (heap < 0) {
        heap = info->currentHeap;
    }
    hd = &info->heapArray[heap];
    size += 0x20;
    size = W49_ROUNDUP32(size);
    for (cell = hd->free; cell; cell = cell->next) {
        if (size <= cell->size) {
            break;
        }
    }
    if (!cell) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    leftover = cell->size - size;
    if (leftover < 0x40) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = size;
        newCell = (W49Cell *)((u8 *)cell + size);
        newCell->size = leftover;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next) {
            newCell->next->prev = newCell;
        }
        if (newCell->prev) {
            newCell->prev->next = newCell;
        } else {
            hd->free = newCell;
        }
    }
    hd->allocated = DLAddFront(hd->allocated, cell);
    OS_RestoreInterrupts(enabled);
    return (u8 *)cell + 0x20;
}

#pragma thumb reset
