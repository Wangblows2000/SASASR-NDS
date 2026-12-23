/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CharInfo_LoadVram();
s32 PaletteInfo_LoadVram();

void Sprite_LoadVram(u8 *p0) {
    CharInfo_LoadVram(*(u32 *)((u8 *)p0 + 0xc));
    PaletteInfo_LoadVram(*(u32 *)((u8 *)p0 + 0x8));
}

#pragma thumb reset
