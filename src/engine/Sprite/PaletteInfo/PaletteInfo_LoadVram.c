/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PaletteInfo_AllocAndLoad();

void PaletteInfo_LoadVram(u8 *p0) {
    if ((*(u32 *)((u8 *)p0 + 0x54) & 1) != 0) {
        if (*(u32 *)((u8 *)p0 + 0x68) == 0) {
            s32 t0 = *(u8 *)((u8 *)p0 + 0x60);
            if (t0 == 0) {
                PaletteInfo_AllocAndLoad(p0, t0);
                *(u8 *)((u8 *)p0 + 0x60) = 1;
            }
        }
    }
    *(u32 *)((u8 *)p0 + 0x68) = (*(u32 *)((u8 *)p0 + 0x68) + 0x1);
}

#pragma thumb reset
