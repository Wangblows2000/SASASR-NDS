/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SND_GetWaveDataAddress();
s32 SND_SetWaveDataAddress();
s32 SND_InvalidateWaveData();

void SingleWaveDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = SND_GetWaveDataAddress(p2, p3);
    if ((s32)p0 == t0) {
        SND_SetWaveDataAddress(p2, p3, 0);
    }
    SND_InvalidateWaveData(p0, ((s32)p0 + (s32)p1));
}

#pragma thumb reset
