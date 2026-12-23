/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ForceStopStrm_sndarc_stream();
s32 NNSi_SndFaderSet();

void ArcStrm_Stop(s32 p0, s32 p1) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x118) << 0x1e) >> 0x1f);
    if (t0 == 0) {
        ForceStopStrm_sndarc_stream(p0, t0, p1);
        return;
    }
    if ((s32)p1 == 0) {
        ForceStopStrm_sndarc_stream();
        return;
    }
    NNSi_SndFaderSet(((u8 *)p0 + 0xf0), 0);
    *(u32 *)((u8 *)p0 + 0x118) = (8 | *(u32 *)((u8 *)p0 + 0x118));
    *(u32 *)((u8 *)p0 + 0x158) = 0;
}

#pragma thumb reset
