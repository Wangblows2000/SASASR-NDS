/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Heap_Free();

void Movie_Free(s32 p0) {
    Heap_Free(1, p0);
}

#pragma thumb reset
