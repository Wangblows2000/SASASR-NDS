/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Sprite_SetCell();

void MinimapItem_SetCell(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        Sprite_SetCell(t0);
    }
}

#pragma thumb reset
