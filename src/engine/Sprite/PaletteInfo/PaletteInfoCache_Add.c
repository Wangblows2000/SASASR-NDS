/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPaletteInfoTree[];
s32 PaletteInfoTree_Insert();

void PaletteInfoCache_Add(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)p0 = 0;
    PaletteInfoTree_Insert(sPaletteInfoTree, p0);
}

#pragma thumb reset
