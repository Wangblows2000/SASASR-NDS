/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SBQueryEngineAddQueryKey(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 < 0x14) {
        *(u32 *)((u8 *)p0 + 0x40) = (t0 + 0x1);
        *(u8 *)(((s32)p0 + t0) + 0x2c) = p1;
    }
}

#pragma thumb reset
