/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 gpiSendOrBufferStringLenToPeer();

void gpiSendOrBufferString(s32 p0, s32 p1, s32 p2) {
    s32 t0 = strlen(p2);
    gpiSendOrBufferStringLenToPeer(p0, p1, p2, t0);
}

#pragma thumb reset
