#include <nitro/types.h>
#include "w49/thread.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_SleepThread(W49ThreadQueue *queue);
BOOL OS_TryLockMutex(W49Mutex *mutex);

#pragma thumb on

void OS_LockMutex(W49Mutex *mutex) {
    u32 enabled = OS_DisableInterrupts();
    W49Thread *cur = OSi_ThreadInfo.current;
    for (;;) {
        if (OS_TryLockMutex(mutex)) {
            break;
        }
        cur->mutex = mutex;
        OS_SleepThread(&mutex->queue);
        cur->mutex = 0;
    }
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
