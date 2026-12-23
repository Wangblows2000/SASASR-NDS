/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gMinimap[];
s32 Minimap_RemoveItem();
s32 Minimap_AddItem();

void Racer_SetMinimapType(s32 p0, s32 p1) {
    Minimap_RemoveItem(*(u32 *)gMinimap, ((u8 *)p0 + 0x7e8));
    *(u32 *)((u8 *)p0 + 0x7ec) = p1;
    Minimap_AddItem(*(u32 *)gMinimap, ((u8 *)p0 + 0x7e8));
}

#pragma thumb reset
