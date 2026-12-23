#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_WakeupThread(void *q);

void CARDi_EndTask(UnkCard_02128940 *c) {
    void (*cb)(void *) = c->cb;
    void *arg = c->cbArg;
    u32 en = OS_DisableInterrupts();
    c->flags &= ~0x4c;
    OS_WakeupThread(c->busyQueue);
    OS_RestoreInterrupts(en);
    if (cb != 0) {
        cb(arg);
    }
}

#pragma thumb reset
