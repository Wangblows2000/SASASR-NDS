/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Sprite_Unload();

s32 MinimapItem_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        Sprite_Unload(t0);
    }
    return (s32)p0;
}

#pragma thumb reset
