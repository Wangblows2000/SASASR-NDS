/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SendClosedOnSocket();

void gti2SendClosed(u8 *p0) {
    gti2SendClosedOnSocket(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)p0, *(u16 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
