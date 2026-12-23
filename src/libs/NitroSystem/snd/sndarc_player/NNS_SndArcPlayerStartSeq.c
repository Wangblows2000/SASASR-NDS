/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndArcGetSeqInfo();
s32 StartSeq();

s32 NNS_SndArcPlayerStartSeq(s32 p0, s32 p1) {
    s32 t0 = NNS_SndArcGetSeqInfo(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = StartSeq(p0, *(u8 *)((u8 *)t0 + 0x9), *(u16 *)((u8 *)t0 + 0x4), *(u8 *)((u8 *)t0 + 0x8), t0, p1);
    return t1;
}

#pragma thumb reset
