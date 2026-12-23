/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossConnectionState[];
s32 AOSS_CallProgressCallback();

s32 AOSS_SetProgress(s32 p0) {
    if ((s32)p0 == -1) {
        *(u32 *)((u8 *)sAossConnectionState + 0x4) = p0;
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)sAossConnectionState + 0x4);
    if (t0 != (s32)p0) {
        *(u32 *)((u8 *)sAossConnectionState + 0x4) = p0;
        s32 t1 = AOSS_CallProgressCallback(p0, sAossConnectionState, t0);
        return t1;
    }
    return 0;
}

#pragma thumb reset
