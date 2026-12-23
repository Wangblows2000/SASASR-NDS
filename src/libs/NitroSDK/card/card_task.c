#include <nitro/types.h>
#include "libs/NitroSDK/card/card_task.h"
#include "libs/NitroSDK/card/card_backup.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

/* card/backup command context at cardi_common */

#pragma thumb on

BOOL CARDi_ExecuteTask(void (*task)(UnkCard_02128940 *), BOOL async) {
    UnkCard_02128940 *c = (UnkCard_02128940 *)&cardi_common;
    if (async) {
        OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)c->thread, c->prio);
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

/* card/backup command context at cardi_common */

#pragma thumb on

void CARDi_TaskThread(void *arg) {
    UnkCard_02128940 *c = (UnkCard_02128940 *)&cardi_common;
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

/* card/backup command context at cardi_common */

#pragma thumb on

BOOL CARDi_WaitTask(UnkCard_02128940 *c, BOOL set, void (*cb)(void *), void *arg) {
    u32 en = OS_DisableInterrupts();
    while (c->flags & 4) {
        OS_SleepThread((s32)c->busyQueue);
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

/* card/backup command context at cardi_common */

#pragma thumb on

void CARDi_EndTask(UnkCard_02128940 *c) {
    void (*cb)(void *) = c->cb;
    void *arg = c->cbArg;
    u32 en = OS_DisableInterrupts();
    c->flags &= ~0x4c;
    OS_WakeupThread((OSThreadQueue *)c->busyQueue);
    OS_RestoreInterrupts(en);
    if (cb != 0) {
        cb(arg);
    }
}

#pragma thumb reset

