#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SleepThread(void *q);

BOOL CARDi_WaitTask(UnkCard_02128940 *c, BOOL set, void (*cb)(void *), void *arg) {
    u32 en = OS_DisableInterrupts();
    while (c->flags & 4) {
        OS_SleepThread(c->busyQueue);
    }
    if (set) {
        c->flags |= 4;
        c->cb = cb;
        c->cbArg = arg;
    }
    OS_RestoreInterrupts(en);
    return *c->cmd == 0;
}

#pragma thumb reset
