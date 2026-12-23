/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2ConnectionSendData();

void gti2SendPong(s32 p0, u8 *p1, s32 p2) {
    *(u8 *)((u8 *)p1 + 0x2) = 0x67;
    gti2ConnectionSendData(p0, p1, p2);
}

#pragma thumb reset
