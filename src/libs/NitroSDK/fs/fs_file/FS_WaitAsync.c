#include <nitro/types.h>
#include <w46/cmd.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SleepThread(void *q);
void FSi_ExecuteSyncCommand(UnkCmd_020ca658 *p);

static inline BOOL isBusy_020cb160(UnkCmd_020ca658 *p) {
    BOOL r;
    if (p->flags & 1) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL FS_WaitAsync(UnkCmd_020ca658 *p) {
    BOOL r = FALSE;
    u32 en = OS_DisableInterrupts();
    if (isBusy_020cb160(p) != FALSE) {
        if (!(*(volatile u32 *)&p->flags & 0x44)) {
            r = TRUE;
        } else {
            r = FALSE;
        }
        if (r) {
            p->flags |= 4;
        }
    }
    OS_RestoreInterrupts(en);
    if (r) {
        FSi_ExecuteSyncCommand(p);
    } else {
        en = OS_DisableInterrupts();
        while (p->flags & 1) {
            OS_SleepThread(p->queue);
        }
        OS_RestoreInterrupts(en);
    }
    return p->result == 0;
}

#pragma thumb reset
