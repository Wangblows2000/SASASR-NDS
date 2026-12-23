/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndUnlockChannel();

void NNS_SndStrmFreeChannel(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t0 != 0) {
        NNS_SndUnlockChannel(t0);
        *(u32 *)((u8 *)p0 + 0x4c) = 0;
        *(u32 *)((u8 *)p0 + 0x50) = 0;
    }
}

#pragma thumb reset
