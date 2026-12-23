#include <nitro/types.h>
#include "w49/mutex.h"

void OSi_DequeueItem(W49Thread *thread, W49MutexRaw *mutex);

#pragma thumb on

void OSi_UnlockMutexCore(W49MutexRaw *mutex, u32 type) {
    u32 enabled;
    BOOL unlocked;
    W49Thread *cur;
    enabled = OS_DisableInterrupts();
    cur = OSi_ThreadInfo.current;
    unlocked = FALSE;
    if (type != 0 && type != W49_MUTEX_TYPE(mutex)) {
        OS_RestoreInterrupts(enabled);
        return;
    }
    switch (W49_MUTEX_TYPE(mutex)) {
    case 0x10000000:
    case 0x30000000:
        if (mutex->thread == cur) {
            W49_MUTEX_SET_COUNT(mutex, *(volatile u32 *)&mutex->state - 1);
            if (W49_MUTEX_COUNT(mutex) == 0) {
                unlocked = TRUE;
            }
        }
        break;
    case 0x20000000:
        W49_MUTEX_SET_COUNT(mutex, mutex->state - 1);
        if (W49_MUTEX_COUNT(mutex) == 0) {
            unlocked = TRUE;
        }
        break;
    default:
        OS_RestoreInterrupts(enabled);
        return;
    }
    if (unlocked) {
        OSi_DequeueItem(cur, mutex);
        mutex->thread = 0;
        mutex->state &= 0x00ffffff;
        OS_WakeupThread(&mutex->queue);
    }
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
