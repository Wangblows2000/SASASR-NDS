/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SNDiff();

void gti2IncomingBufferMessageCompare(u8 *p0, u8 *p1) {
    gti2SNDiff(*(u16 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
