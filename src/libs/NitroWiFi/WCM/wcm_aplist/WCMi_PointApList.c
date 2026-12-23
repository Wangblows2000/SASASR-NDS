/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 WCMi_GetSystemWork();
s32 OS_RestoreInterrupts();
s32 WcmSearchIndexedApList();

s32 WCMi_PointApList(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WCMi_GetSystemWork();
    if (t1 == 0) {
        OS_RestoreInterrupts(t0);
        return 0;
    }
    s32 t2 = WcmSearchIndexedApList(p0);
    if (t2 == 0) {
        OS_RestoreInterrupts(t0);
        return 0;
    }
    OS_RestoreInterrupts(t0);
    return (t2 + 0x10);
}

#pragma thumb reset
