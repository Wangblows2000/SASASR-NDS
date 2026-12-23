/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ScreenFade_FadeTo(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u16 *)((u8 *)p0 + 0x14) = p1;
    *(u32 *)((u8 *)p0 + 0x20) = ((s32)p2 << 0xc);
    *(u8 *)((u8 *)p0 + 0x11) = 1;
    *(u32 *)((u8 *)p0 + 0x18) = p3;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
}

#pragma thumb reset
