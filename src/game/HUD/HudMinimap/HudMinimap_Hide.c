/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MinimapBackground_Hide();

void HudMinimap_Hide(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x30);
    if (t0 != 0) {
        MinimapBackground_Hide(t0);
    }
}

#pragma thumb reset
