/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiParticles_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x28);
}

#pragma thumb reset
