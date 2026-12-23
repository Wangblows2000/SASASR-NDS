/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();
extern u8 sSprites_util_cursor[];

void DWCUtilCursor_Init(void) {
    s32 t0 = DWCUtilHeap_Alloc(0x10, 4);
    *(u32 *)sSprites_util_cursor = t0;
}

#pragma thumb reset
