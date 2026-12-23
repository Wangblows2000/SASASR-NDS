/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndArcGetStrmInfo();
s32 ArcStrm_Prepare();

s32 NNS_SndArcStrmPrepare(s32 p0, s32 p1, s32 p2) {
    s32 t0 = NNS_SndArcGetStrmInfo(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ArcStrm_Prepare(p0, t0, *(u8 *)((u8 *)t0 + 0x6), *(u8 *)((u8 *)t0 + 0x5), p1, p2, 0, 0, 0, 0);
    return t1;
}

#pragma thumb reset
