/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void gti2UShortToBuffer(s32 p0, s32 p1, s32 p2) {
    *(u8 *)((u8 *)p0 + (s32)p1) = ((s32)(s32)p2 >> 8);
    *(u8 *)((u8 *)p0 + (s32)((u8 *)p1 + 0x1)) = p2;
}

#pragma thumb reset
