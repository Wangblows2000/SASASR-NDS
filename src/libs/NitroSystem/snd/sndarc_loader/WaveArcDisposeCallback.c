/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c7d98();
s32 SND_InvalidateWaveData();
s32 SND_DestroyWaveArc();

void WaveArcDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020c7d98(p0, p2, p3);
    SND_InvalidateWaveData(p0, ((s32)p0 + (s32)p1));
    SND_DestroyWaveArc(p0);
}

#pragma thumb reset
