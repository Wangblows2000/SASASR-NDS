#include <nitro/types.h>
#include "engine/Sprite/PaletteInfo.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void PaletteInfoCache_Add(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)p0 = 0;
    PaletteInfoTree_Insert((UnkTree_0203f61c *)((u8 *)&sPaletteInfoTree), (UnkStruct_0203f61c *)p0);
}

#pragma thumb reset
