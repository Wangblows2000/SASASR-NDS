/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ForceStopSeq();
s32 NNSi_SndFaderSet();
s32 SetPlayerPriority();

void NNSi_SndPlayerStopSeq(s32 p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x2c);
        if (t0 != 0) {
            if ((s32)p1 == 0) {
                ForceStopSeq(p0, t0, p1);
                return;
            }
            NNSi_SndFaderSet(((u8 *)p0 + 0x1c), 0);
            SetPlayerPriority(p0, 0);
            *(u8 *)((u8 *)p0 + 0x2c) = 2;
        }
    }
}

#pragma thumb reset
