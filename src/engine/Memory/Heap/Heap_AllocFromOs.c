/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOsHeap[];
s32 OS_AllocFromHeap();

void Heap_AllocFromOs(s32 p0) {
    OS_AllocFromHeap(0, *(u32 *)sOsHeap, p0);
}

#pragma thumb reset
