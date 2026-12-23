/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NNS_SndStrmHandleRelease(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x154) = 0;
        *(u32 *)p0 = 0;
    }
}

#pragma thumb reset
