/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_GetSizeOfBG();
s32 BgVram_Init();
s32 GX_GetSizeOfSubBG();
s32 GX_GetSizeOfOBJ();
s32 ObjVram_Init();
s32 GX_GetSizeOfSubOBJ();
s32 PaletteSlots_Init();
s32 SpriteRenderer_Init();

void Display_ResetVramManagers(void) {
    s32 t0 = GX_GetSizeOfBG();
    BgVram_Init(1, t0);
    s32 t1 = GX_GetSizeOfSubBG();
    BgVram_Init(2, t1);
    s32 t2 = GX_GetSizeOfOBJ();
    ObjVram_Init(1, t2);
    s32 t3 = GX_GetSizeOfSubOBJ();
    ObjVram_Init(2, t3);
    PaletteSlots_Init(1, 1);
    PaletteSlots_Init(2, 1);
    SpriteRenderer_Init();
}

#pragma thumb reset
