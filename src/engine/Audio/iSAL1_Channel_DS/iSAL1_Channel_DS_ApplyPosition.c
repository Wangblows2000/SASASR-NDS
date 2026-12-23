/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Channel_ApplyPosition();
s32 iSAL1_Channel_DS_PS2CalcAndSetVolume();

void iSAL1_Channel_DS_ApplyPosition(s32 p0) {
    s32 t0 = iSAL1_Channel_ApplyPosition();
    if (t0 == 0) {
        iSAL1_Channel_DS_PS2CalcAndSetVolume(p0);
    }
}

#pragma thumb reset
