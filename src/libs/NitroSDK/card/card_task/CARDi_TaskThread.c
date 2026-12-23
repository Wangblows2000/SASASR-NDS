#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SleepThread(void *q);
BOOL CARDi_ExecuteTask(void (*task)(UnkCard_02128940 *), BOOL async);

void CARDi_TaskThread(void *arg) {
    UnkCard_02128940 *c = &cardi_common;
    for (;;) {
        u32 en = OS_DisableInterrupts();
        for (;;) {
            if (c->flags & 8) {
                break;
            }
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(en);
        CARDi_ExecuteTask(c->task, FALSE);
    }
}

#pragma thumb reset
