/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 WMi_CheckInitialized();
s32 OS_RestoreInterrupts();
s32 WMi_GetSystemWork();

s32 WM_SetIndCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WMi_CheckInitialized();
    if (t1 != 0) {
        OS_RestoreInterrupts(t0);
        return t1;
    }
    s32 t2 = WMi_GetSystemWork(t1);
    *(u32 *)(t2 + 0xc8) = p0;
    OS_RestoreInterrupts(t0);
    return 0;
}

#pragma thumb reset
