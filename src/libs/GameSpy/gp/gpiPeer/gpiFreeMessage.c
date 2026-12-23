/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();

void gpiFreeMessage(u8 *p0) {
    gsifree(*(u32 *)p0);
    *(u32 *)p0 = 0;
}

#pragma thumb reset
