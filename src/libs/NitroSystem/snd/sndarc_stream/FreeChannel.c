/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndStrmFreeChannel();

void FreeChannel(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x128);
    if (t0 != 0) {
        *(u32 *)((u8 *)p0 + 0x128) = (t0 - 0x1);
        if ((t0 - 0x1) == 0) {
            NNS_SndStrmFreeChannel(p0, 0x128, (t0 - 0x1));
        }
    }
}

#pragma thumb reset
