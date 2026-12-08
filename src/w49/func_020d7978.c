#include <nitro/types.h>
#include "w49/alloc.h"

#pragma thumb on

s32 func_020d7978(u32 id, void *start, void *end) {
    u32 enabled = func_020d83fc();
    W49HeapInfo *info = data_02129984[id];
    s32 heap;
    start = (void *)W49_ROUNDUP32(start);
    end = (void *)W49_ROUNDDOWN32(end);
    for (heap = 0; heap < info->numHeaps; heap++) {
        W49HeapDesc *hd = &info->heapArray[heap];
        if (hd->size < 0) {
            W49Cell *cell;
            hd->size = (u8 *)end - (u8 *)start;
            cell = (W49Cell *)start;
            cell->prev = 0;
            cell->next = 0;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = 0;
            func_020d8410(enabled);
            return heap;
        }
    }
    func_020d8410(enabled);
    return -1;
}

#pragma thumb reset
