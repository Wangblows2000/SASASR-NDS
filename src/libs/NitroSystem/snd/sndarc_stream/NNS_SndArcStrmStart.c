/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndArcStrmPrepare();
s32 NNS_SndArcStrmStartPrepared();

s32 NNS_SndArcStrmStart(s32 p0) {
    s32 t0 = NNS_SndArcStrmPrepare();
    if (t0 == 0) {
        return 0;
    }
    NNS_SndArcStrmStartPrepared(p0);
    return 1;
}

#pragma thumb reset
