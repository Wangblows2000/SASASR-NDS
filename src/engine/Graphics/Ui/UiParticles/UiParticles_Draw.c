/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiParticles_Draw(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        if (((u32)(*(u8 *)(t0 + 0xce) << 0x1f) >> 0x1f) == 0) {
            return 0;
        }
    }
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1f) >> 0x1f) != 0) {
        if (*(u16 *)((u8 *)p0 + 0xcc) != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
