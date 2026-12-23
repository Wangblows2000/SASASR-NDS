/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dIsImagePaletteReadyToUse(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8) != -1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
