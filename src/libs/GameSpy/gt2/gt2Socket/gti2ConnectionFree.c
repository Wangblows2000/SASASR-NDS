/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2ConnectionCleanup();

void gti2ConnectionFree(u8 *p0) {
    gti2ConnectionCleanup(*(u32 *)p0);
}

#pragma thumb reset
