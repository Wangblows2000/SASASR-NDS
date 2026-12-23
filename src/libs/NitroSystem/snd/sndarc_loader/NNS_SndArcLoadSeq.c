/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_SndArcLoadSeq();

s32 NNS_SndArcLoadSeq(s32 p0, s32 p1) {
    s32 t0 = NNSi_SndArcLoadSeq(p0, 0xff, p1, 1, 0);
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
