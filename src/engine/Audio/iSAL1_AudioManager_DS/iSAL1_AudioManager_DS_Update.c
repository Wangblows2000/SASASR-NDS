/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndMain();
s32 SND_GetChannelStatus();
s32 iSAL1_AudioManager_Update();

s32 iSAL1_AudioManager_DS_Update(s32 p0, s32 p1) {
    NNS_SndMain();
    s32 t0 = SND_GetChannelStatus();
    *(u32 *)((u8 *)p0 + 0x168) = t0;
    s32 t1 = iSAL1_AudioManager_Update(p0, p1);
    s32 v2 = t1;
    if (t1 == 0) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
