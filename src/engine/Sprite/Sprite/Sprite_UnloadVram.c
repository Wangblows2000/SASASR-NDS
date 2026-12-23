/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CharInfo_UnloadVram();
s32 PaletteInfo_UnloadVram();

void Sprite_UnloadVram(u8 *p0) {
    CharInfo_UnloadVram(*(u32 *)((u8 *)p0 + 0xc));
    PaletteInfo_UnloadVram(*(u32 *)((u8 *)p0 + 0x8));
}

#pragma thumb reset
