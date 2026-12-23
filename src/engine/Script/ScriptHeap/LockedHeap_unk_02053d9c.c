/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void LockedHeap_unk_02053d9c(u8 *p0, s32 p1, s32 p2) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x8))(p0, p1, p2, *(u32 *)((u8 *)*(u32 *)p0 + 0x8));
}

#pragma thumb reset
