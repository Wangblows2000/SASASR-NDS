/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gScreenFade[];
s32 ScreenFade_FadeTo();

void Script_FadeScreen(s32 p0, u8 *p1) {
    s32 v0 = 0;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) != 0) {
        v0 = 0x1f;
    }
    ScreenFade_FadeTo(*(u32 *)gScreenFade, 0x7fff, ((u32)(v0 << 0x18) >> 0x18), 0x2000);
    *(u8 *)((u8 *)*(u32 *)gScreenFade + 0x12) = 1;
}

#pragma thumb reset
