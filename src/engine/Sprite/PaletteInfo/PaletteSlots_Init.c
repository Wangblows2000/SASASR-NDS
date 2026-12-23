/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sFreeBgPalettesMain[];

void PaletteSlots_Init(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        if ((1 & (s32)p1) != 0) {
            *(u32 *)((u8 *)sFreeBgPalettesMain + 0x8) = 0xffff;
        }
    }
    if (((s32)p0 & 2) != 0) {
        if ((1 & (s32)p1) != 0) {
            *(u32 *)((u8 *)sFreeBgPalettesMain + 0x4) = 0xffff;
        }
    }
    if (((s32)p0 & 1) != 0) {
        if ((2 & (s32)p1) != 0) {
            *(u32 *)sFreeBgPalettesMain = 0xffff;
        }
    }
    if (((s32)p0 & 2) != 0) {
        if ((2 & (s32)p1) != 0) {
            *(u32 *)((u8 *)sFreeBgPalettesMain + 0xc) = 0xffff;
        }
    }
}

#pragma thumb reset
