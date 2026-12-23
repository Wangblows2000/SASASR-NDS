/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWFSiWork[];

s32 WFS_GetCurrentBitmap(void) {
    s32 t0 = *(u32 *)((u8 *)sWFSiWork + 0x28);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x474);
    }
    return 0;
}

#pragma thumb reset
