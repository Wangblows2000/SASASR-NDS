/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayFree();
s32 gsifree();

void ghiFreePost(u8 *p0) {
    ArrayFree(*(u32 *)p0);
    gsifree(p0);
}

#pragma thumb reset
