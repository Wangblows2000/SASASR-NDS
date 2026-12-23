/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiTexture_GetWidth(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x1c) + 0xc);
}

#pragma thumb reset
