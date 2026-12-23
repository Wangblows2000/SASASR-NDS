#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
BOOL MBi_IsCommSizeValid(u32 a, u32 b, u32 c);

BOOL MB_SetParentCommParam(u16 a, u16 b) {
    s32 e = OS_DisableInterrupts();
    if (sWork_mb_wm.work[0x50d] != 0) {
        OS_RestoreInterrupts(e);
        return FALSE;
    }
    if (!MBi_IsCommSizeValid(a, 8, b)) {
        OS_RestoreInterrupts(e);
        return FALSE;
    }
    *(u16 *)(sWork_mb_wm.work + 0x10) = b;
    *(u16 *)(sWork_mb_wm.work + 0x500) = a;
    *(u16 *)(sWork_mb_wm.work + 0x502) = 8;
    OS_RestoreInterrupts(e);
    return TRUE;
}

#pragma thumb reset
