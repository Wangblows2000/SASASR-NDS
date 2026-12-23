/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void G2x_SetBlendBrightness_(u8 *p0, s32 p1, s32 p2) {
    if ((s32)p2 < 0) {
        *(u16 *)p0 = ((s32)p1 | 0xc0);
        *(u16 *)((u8 *)p0 + 0x4) = -(s32)p2;
        return;
    }
    *(u16 *)p0 = ((s32)p1 | 0x80);
    *(u16 *)((u8 *)p0 + 0x4) = p2;
}

#pragma thumb reset
