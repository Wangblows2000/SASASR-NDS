/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndArcGetSeqArcInfo();
s32 NNS_SndArcGetFileAddress();
s32 NNSi_SndSeqArcGetSeqInfo();
s32 StartSeqArc();

s32 NNS_SndArcPlayerStartSeqArc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = NNS_SndArcGetSeqArcInfo(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = NNS_SndArcGetFileAddress(*(u32 *)t0);
    if (t1 == 0) {
        return 0;
    }
    s32 t2 = NNSi_SndSeqArcGetSeqInfo(t1, p2);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = StartSeqArc(p0, *(u8 *)((u8 *)t2 + 0x9), *(u16 *)((u8 *)t2 + 0x4), *(u8 *)((u8 *)t2 + 0x8), t2, t1, p1, p2);
    return t3;
}

#pragma thumb reset
