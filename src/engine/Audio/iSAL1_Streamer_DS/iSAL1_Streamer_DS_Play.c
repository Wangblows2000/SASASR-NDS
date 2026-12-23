/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Play();
s32 NNS_SndArcStrmStart();

s32 iSAL1_Streamer_DS_Play(u8 *p0) {
    s32 t0 = iSAL1_Streamer_Play();
    if (t0 != 0) {
        return 1;
    }
    NNS_SndArcStrmStart(((u8 *)p0 + 0x820c), 0, 0);
    *(u32 *)((u8 *)p0 + 0x7c) = 4;
    return 0;
}

#pragma thumb reset
