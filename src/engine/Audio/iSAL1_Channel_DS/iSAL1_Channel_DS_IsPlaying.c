/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_AudioManager_DS_GetActiveChannelMask();
s32 iSAL1_Channel_IsPlaying();

s32 iSAL1_Channel_DS_IsPlaying(u8 *p0) {
    s32 t0 = iSAL1_AudioManager_DS_GetActiveChannelMask(*(u32 *)((u8 *)p0 + 0x68));
    s32 t1 = *(s8 *)((u8 *)p0 + 0x94);
    s32 t2 = (1 << *(s8 *)((u8 *)p0 + 0x94));
    s32 v3 = 1;
    if (t2 != (t0 & (1 << *(s8 *)((u8 *)p0 + 0x94)))) {
        s32 t4 = iSAL1_Channel_IsPlaying(p0, t1, t2, v3);
        v3 = t4;
    }
    return v3;
}

#pragma thumb reset
