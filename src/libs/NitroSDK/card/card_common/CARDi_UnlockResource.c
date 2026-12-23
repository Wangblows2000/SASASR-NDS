#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_Terminate(void);
void OS_WakeupThread(void *q);

void CARDi_UnlockResource(s32 id, s32 mode) {
    UnkCard_02128940 *c = &cardi_common;
    u32 en = OS_DisableInterrupts();
    if (c->lockId != id || c->lockCount == 0) {
        OS_Terminate();
    } else {
        if (c->lockMode != mode) {
            OS_Terminate();
        }
        if (--c->lockCount == 0) {
            c->lockId = -3;
            c->lockMode = 0;
            OS_WakeupThread(c->queue);
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
