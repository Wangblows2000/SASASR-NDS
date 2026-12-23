/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Stop();
s32 NNS_SndArcStrmStop();

s32 iSAL1_Streamer_DS_Stop(u8 *p0) {
    s32 t0 = iSAL1_Streamer_Stop();
    if (t0 != 0) {
        return 1;
    }
    NNS_SndArcStrmStop(((u8 *)p0 + 0x820c), 0);
    *(u32 *)((u8 *)p0 + 0x7c) = 2;
    *(u32 *)((u8 *)p0 + 0x8210) = 0;
    return 0;
}

#pragma thumb reset
