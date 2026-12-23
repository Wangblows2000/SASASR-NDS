/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndArcGetFileAddress();
s32 NNS_SndArcGetCurrent();
void WaveArcDisposeCallback();
s32 NNSi_SndArcLoadFile();
s32 NNS_SndArcSetFileAddress();

s32 LoadWaveArc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = NNS_SndArcGetFileAddress();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 v2;
        if ((s32)p2 != 0) {
            s32 t3 = NNS_SndArcGetCurrent();
            v2 = t3;
        } else {
            v2 = 0;
        }
        s32 t4 = NNSi_SndArcLoadFile(p0, (u32)WaveArcDisposeCallback, v2, p0, p1);
        if ((s32)p2 != 0) {
            if (t4 != 0) {
                NNS_SndArcSetFileAddress(p0, t4);
            }
        }
        v1 = t4;
    }
    return v1;
}

#pragma thumb reset
