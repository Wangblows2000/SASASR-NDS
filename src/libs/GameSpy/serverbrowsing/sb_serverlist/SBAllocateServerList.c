/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayNew();

void SBAllocateServerList(u8 *p0) {
    s32 t0 = ArrayNew(4, 0x64, 0);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u32 *)((u8 *)p0 + 0x7d8) = 0;
}

#pragma thumb reset
