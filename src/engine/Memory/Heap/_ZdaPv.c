/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Heap_Free();

void _ZdaPv(s32 p0) {
    Heap_Free(2, p0);
}

#pragma thumb reset
