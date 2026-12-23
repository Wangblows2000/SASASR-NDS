#include <nitro/types.h>
#include "libs/NitroSDK/os/os_alloc.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_valarm.h"

#pragma thumb on

s32 DLAddFront(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x4) = (u32)p0;
    *(u32 *)p1 = 0;
    if ((s32)p0 != 0) {
        *(u32 *)p0 = (u32)p1;
    }
    return (s32)p1;
}

s32 DLExtract(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    if (t0 != 0) {
        *(u32 *)t0 = *(u32 *)p1;
    }
    s32 t1 = *(u32 *)p1;
    if (t1 == 0) {
        return *(u32 *)((u8 *)p1 + 0x4);
    }
    *(u32 *)((u8 *)t1 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    return (s32)p0;
}

#pragma thumb reset

#define W49_ROUNDUP32(x)   (((u32)(x) + 0x1f) & ~0x1f)
#define W49_ROUNDDOWN32(x) ((u32)(x) & ~0x1f)

#pragma thumb on

void *OS_AllocFromHeap(u32 id, s32 heap, s32 size) {
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *info = OSiHeapInfo[id];
    HeapDesc *hd;
    Cell *cell;
    Cell *newCell;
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
        hd->free = (Cell *)DLExtract((s32)hd->free, (u8 *)cell);
    } else {
        cell->size = size;
        newCell = (Cell *)((u8 *)cell + size);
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
    hd->allocated = (Cell *)DLAddFront((u8 *)hd->allocated, (u8 *)cell);
    OS_RestoreInterrupts(enabled);
    return (u8 *)cell + 0x20;
}

s32 OS_SetCurrentHeap(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)*(u32 *)((u8 *)OSiHeapInfo + ((s32)p0 << 2));
    s32 t2 = *(u32 *)((u8 *)OSiHeapInfo + ((s32)p0 << 2));
    *(u32 *)t2 = p1;
    ((s32 (*)())OS_RestoreInterrupts)(t0, t2, ((s32)p0 << 2));
    return t1;
}

void *OS_InitAlloc(u32 id, W49HeapInfo *info, void *hi, s32 maxHeaps) {
    u32 arraySize;
    u32 enabled = OS_DisableInterrupts();
    s32 i;
    OSiHeapInfo[id] = (OSHeapInfo *)info;
    arraySize = sizeof(HeapDesc) * maxHeaps;
    info->heapArray = (HeapDesc *)(info + 1);
    info->numHeaps = maxHeaps;
    for (i = 0; i < info->numHeaps; i++) {
        HeapDesc *hd = &info->heapArray[i];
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

s32 OS_CreateHeap(u32 id, void *start, void *end) {
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *info = OSiHeapInfo[id];
    s32 heap;
    start = (void *)W49_ROUNDUP32(start);
    end = (void *)W49_ROUNDDOWN32(end);
    for (heap = 0; heap < info->numHeaps; heap++) {
        HeapDesc *hd = &info->heapArray[heap];
        if (hd->size < 0) {
            Cell *cell;
            hd->size = (u8 *)end - (u8 *)start;
            cell = (Cell *)start;
            cell->prev = 0;
            cell->next = 0;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = 0;
            OS_RestoreInterrupts(enabled);
            return heap;
        }
    }
    OS_RestoreInterrupts(enabled);
    return -1;
}

#pragma thumb reset

