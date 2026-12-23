#include <nitro/types.h>
#include "w49/thread.h"

W49Mutex *OSi_RemoveMutexLinkFromQueue(void *queue);
void OS_WakeupThread(W49ThreadQueue *queue);

#pragma thumb on

void OSi_UnlockAllMutex(W49Thread *thread) {
    W49Mutex *mutex;
    while (thread->mutexQueue.head) {
        mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = 0;
        mutex->type = 0;
        OS_WakeupThread(&mutex->queue);
    }
}

#pragma thumb reset
