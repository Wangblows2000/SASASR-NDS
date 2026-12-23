/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gMinimap[];
s32 Minimap_Draw();

void HudMinimap_Draw(void) {
    s32 t0 = *(u32 *)gMinimap;
    if (t0 != 0) {
        if (t0 != 0) {
            Minimap_Draw(t0);
        }
    }
}

#pragma thumb reset
