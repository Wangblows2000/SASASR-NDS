#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

void OS_SetThreadPriority(void *thread, u32 prio);
void OS_WakeupThreadDirect(void *thread);
void CARDi_EndTask(UnkCard_02128940 *c);

BOOL CARDi_ExecuteTask(void (*task)(UnkCard_02128940 *), BOOL async) {
    UnkCard_02128940 *c = &cardi_common;
    if (async) {
        OS_SetThreadPriority(c->thread, c->prio);
        c->task = task;
        c->flags |= 8;
        OS_WakeupThreadDirect(c->thread);
    } else {
        task(c);
        CARDi_EndTask(c);
    }
    if (async) {
        return TRUE;
    }
    return *c->cmd == 0;
}

#pragma thumb reset
