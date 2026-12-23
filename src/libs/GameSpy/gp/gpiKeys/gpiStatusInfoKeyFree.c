/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();

void gpiStatusInfoKeyFree(u8 *p0) {
    gsifree(*(u32 *)p0);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    *(u32 *)p0 = 0;
    gsifree(t0);
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

#pragma thumb reset
