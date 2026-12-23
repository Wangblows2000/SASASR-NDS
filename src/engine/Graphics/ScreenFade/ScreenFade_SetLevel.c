/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ScreenFade_SetLevel(u8 *p0, s32 p1, s32 p2) {
    *(u16 *)((u8 *)p0 + 0x14) = p1;
    *(u32 *)((u8 *)p0 + 0x1c) = ((s32)p2 << 0xc);
    *(u8 *)((u8 *)p0 + 0x11) = 0;
}

#pragma thumb reset
