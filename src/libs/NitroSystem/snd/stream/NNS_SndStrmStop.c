/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ForceStopStrm_stream();

void NNS_SndStrmStop(u8 *p0) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1f) >> 0x1f);
    if (t0 != 0) {
        ForceStopStrm_stream(p0, t0);
    }
}

#pragma thumb reset
