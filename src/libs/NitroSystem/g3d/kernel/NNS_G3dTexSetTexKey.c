/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NNS_G3dTexSetTexKey(u8 *p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p0 + 0x8) = p1;
    }
    if ((s32)p2 != 0) {
        *(u32 *)((u8 *)p0 + 0x18) = p2;
    }
}

#pragma thumb reset
