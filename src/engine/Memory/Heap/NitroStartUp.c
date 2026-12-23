#include <nitro/types.h>

#pragma thumb on

extern void OS_Init(void);
extern u32 OS_GetArenaLo(s32 id);
extern u32 OS_GetArenaHi(s32 id);
extern u32 OS_InitAlloc(s32 id, u32 lo, u32 hi, s32 n);
extern void OS_SetArenaLo(s32 id, u32 p);
extern s32 OS_CreateHeap(s32 id, u32 lo, u32 hi);
extern void OS_SetCurrentHeap(s32 id, s32 heap);
extern void Heap_Init(void);
extern s32 sOsHeap;

void NitroStartUp(void) {
    u32 lo;
    u32 hi;
    s32 heap;
    OS_Init();
    lo = OS_GetArenaLo(0);
    hi = OS_GetArenaHi(0);
    lo = OS_InitAlloc(0, lo, hi, 1);
    OS_SetArenaLo(0, lo);
    lo = (lo + 0x1f) & ~0x1f;
    hi = (hi + 0x1f) & ~0x1f;
    heap = OS_CreateHeap(0, lo, hi);
    sOsHeap = heap;
    OS_SetCurrentHeap(0, heap);
    OS_SetArenaLo(0, hi);
    Heap_Init();
}

#pragma thumb reset
