/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 WCMi_GetSystemWork();
s32 WCMi_GetRssiAverage();
s32 WcmGetLinkLevel();
s32 OS_RestoreInterrupts();

s32 WCM_GetLinkLevel(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WCMi_GetSystemWork();
    s32 v2 = 0;
    if (t1 != 0) {
        s32 t3 = *(u8 *)((u8 *)t1 + 0x12de);
        s32 v4 = v2;
        if (t3 == 9) {
            WCMi_GetRssiAverage(t3, 0x12de);
            s32 t5 = WcmGetLinkLevel();
            v4 = t5;
        }
        v2 = v4;
    }
    OS_RestoreInterrupts(t0);
    return v2;
}

#pragma thumb reset
