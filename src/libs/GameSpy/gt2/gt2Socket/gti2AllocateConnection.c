/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsimalloc();

void gti2AllocateConnection(void) {
    gsimalloc(0xa0);
}

#pragma thumb reset
