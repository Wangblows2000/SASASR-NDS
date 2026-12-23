/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void G2x_ChangeBlendBrightness_(u8 *p0, s32 p1) {
    s32 t0 = *(u16 *)p0;
    if ((s32)p1 < 0) {
        if ((t0 & 0xc0) == 0x80) {
            *(u16 *)p0 = ((t0 & ~0xc0) | 0xc0);
        }
        *(u16 *)((u8 *)p0 + 0x4) = -(s32)p1;
        return;
    }
    if ((0xc0 & t0) == 0xc0) {
        *(u16 *)p0 = ((t0 & ~0xc0) | 0x80);
    }
    *(u16 *)((u8 *)p0 + 0x4) = p1;
}

#pragma thumb reset
