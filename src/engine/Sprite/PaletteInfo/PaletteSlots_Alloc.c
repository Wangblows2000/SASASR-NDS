/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PaletteSlots_AllocWithin();

void PaletteSlots_Alloc(u8 *p0, s32 p1) {
    PaletteSlots_AllocWithin(p0, p1, *(u32 *)p0);
}

#pragma thumb reset
