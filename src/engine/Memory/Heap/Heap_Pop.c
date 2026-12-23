/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gHeapState[];

s32 Heap_Pop(void) {
    *(u32 *)((u8 *)gHeapState + 0x4) = (*(u32 *)((u8 *)gHeapState + 0x4) - 0x1);
    return (s32)gHeapState;
}

#pragma thumb reset
