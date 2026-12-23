/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void LockedHeap_AllocForward(u8 *p0, s32 p1) {
    ((s32 (*)())*(u32 *)*(u32 *)p0)(p0, p1, *(u32 *)*(u32 *)p0);
}

#pragma thumb reset
