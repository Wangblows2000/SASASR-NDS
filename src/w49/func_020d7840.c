#include <nitro/types.h>
#include "w49/alloc.h"

W49Cell *func_020d7814(W49Cell *list, W49Cell *cell);
W49Cell *func_020d7824(W49Cell *list, W49Cell *cell);

#pragma thumb on

void *func_020d7840(u32 id, s32 heap, s32 size) {
    u32 enabled = func_020d83fc();
    W49HeapInfo *info = data_02129984[id];
    W49HeapDesc *hd;
    W49Cell *cell;
    W49Cell *newCell;
    u32 leftover;
    if (!info) {
        func_020d8410(enabled);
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
        func_020d8410(enabled);
        return 0;
    }
    leftover = cell->size - size;
    if (leftover < 0x40) {
        hd->free = func_020d7824(hd->free, cell);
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
    hd->allocated = func_020d7814(hd->allocated, cell);
    func_020d8410(enabled);
    return (u8 *)cell + 0x20;
}

#pragma thumb reset
