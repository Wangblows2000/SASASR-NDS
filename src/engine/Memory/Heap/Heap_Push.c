/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gHeapState[];
extern u8 gHeapStack[];

void Heap_Push(s32 p0) {
    s32 t0 = (*(u32 *)((u8 *)gHeapState + 0x4) + 0x1);
    *(u32 *)((u8 *)gHeapState + 0x4) = t0;
    *(u32 *)((u8 *)gHeapStack + (t0 << 2)) = p0;
}

#pragma thumb reset
