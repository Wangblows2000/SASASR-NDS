#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void MBi_CommEnd(u32 v);
BOOL MBi_IsTaskAvailable(void);
void MBi_EndTaskThread(void (*cb)(void *));
s32 MBi_CallReset(void);
void MBi_OnReset(void *arg);

s32 MB_EndCore(void) {
    s32 ret = 1;
    s32 e = OS_DisableInterrupts();
    if (sWork_mb_wm.work[0x50d] == 0) {
        MBi_CommEnd(0);
    } else if (*(u16 *)(sWork_mb_wm.work + 0x526) == 0) {
        *(u32 *)(sWork_mb_wm.work + 0x5e4) = 0;
        *(u16 *)(sWork_mb_wm.work + 0x526) = 1;
        if (MBi_IsTaskAvailable()) {
            MBi_EndTaskThread(MBi_OnReset);
            ret = 0;
        } else {
            ret = MBi_CallReset();
        }
    }
    OS_RestoreInterrupts(e);
    return ret;
}

#pragma thumb reset
