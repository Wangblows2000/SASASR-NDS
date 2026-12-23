/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayLength();

void SBServerListCount(u8 *p0) {
    ArrayLength(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
