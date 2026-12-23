/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 BlockHeap_Realloc(s32 p0, s32 p1) {
    return (s32)p1;
}

#pragma thumb reset
