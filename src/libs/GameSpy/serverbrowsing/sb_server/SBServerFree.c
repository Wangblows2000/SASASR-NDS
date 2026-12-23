/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 TableFree();
s32 gsifree();

void SBServerFree(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    TableFree(*(u32 *)((u8 *)*(u32 *)p0 + 0x18));
    *(u32 *)((u8 *)t0 + 0x18) = 0;
    gsifree(t0);
}

#pragma thumb reset
