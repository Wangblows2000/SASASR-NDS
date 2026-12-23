/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Channel_Resume();
s32 SND_StartTimer();
s32 SND_FlushCommand();

s32 iSAL1_Channel_DS_Resume(s32 p0) {
    s32 t0 = iSAL1_Channel_Resume();
    s32 v1 = t0;
    if (t0 == 0) {
        if (*(u8 *)((u8 *)p0 + 0x84) == 1) {
            SND_StartTimer((1 << *(s8 *)((u8 *)p0 + 0x94)), 0, 0, 0);
            SND_FlushCommand(0);
        }
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
