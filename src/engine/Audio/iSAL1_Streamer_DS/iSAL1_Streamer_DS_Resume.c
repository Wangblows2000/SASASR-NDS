/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Resume();
s32 NNS_SndArcStrmStart();

s32 iSAL1_Streamer_DS_Resume(s32 p0) {
    s32 t0 = iSAL1_Streamer_Resume();
    if (t0 != 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0x8210) == 1) {
        NNS_SndArcStrmStart(((u8 *)p0 + 0x820c), 0, *(u32 *)((u8 *)p0 + 0x821c));
        *(u32 *)((u8 *)p0 + 0x8210) = 0;
    }
    return 0;
}

#pragma thumb reset
