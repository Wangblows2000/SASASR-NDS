/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 TableRemove();

void gpiRemoveProfile(u8 *p0, s32 p1) {
    TableRemove(*(u32 *)((u8 *)*(u32 *)p0 + 0x5c8), p1, *(u32 *)p0);
}

#pragma thumb reset
