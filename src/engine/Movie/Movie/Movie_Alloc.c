/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Heap_Alloc();

void Movie_Alloc(s32 p0) {
    Heap_Alloc(1, p0);
}

#pragma thumb reset
