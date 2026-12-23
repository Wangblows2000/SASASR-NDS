#include <nitro/types.h>
#include "w49/mutex.h"

void OSi_EnqueueTail(W49Thread *thread, W49MutexRaw *mutex);

#pragma thumb on

BOOL OS_TryLockMutex(W49MutexRaw *mutex) {
    u32 enabled = OS_DisableInterrupts();
    W49Thread *cur = OSi_ThreadInfo.current;
    BOOL ret;
    if (mutex->thread == 0) {
        mutex->state = W49_MUTEX_COUNT(mutex) | 0x10000000;
        W49_MUTEX_SET_COUNT(mutex, mutex->state + 1);
        mutex->thread = cur;
        OSi_EnqueueTail(cur, mutex);
        ret = TRUE;
    } else if (mutex->thread == cur) {
        W49_MUTEX_SET_COUNT(mutex, mutex->state + 1);
        ret = TRUE;
    } else {
        ret = FALSE;
    }
    OS_RestoreInterrupts(enabled);
    return ret;
}

#pragma thumb reset
