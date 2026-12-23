/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();

void gpiRemoveBuddyStatus(u8 *p0) {
    gsifree(*(u32 *)((u8 *)p0 + 0xc));
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    gsifree(t0);
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    gsifree(p0);
}

#pragma thumb reset
