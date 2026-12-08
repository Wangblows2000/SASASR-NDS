#include <nitro/types.h>
#include "w49/thread.h"

W49Mutex *func_020d6930(void *queue);
void func_020d6d60(W49ThreadQueue *queue);

#pragma thumb on

void func_020d7304(W49Thread *thread) {
    W49Mutex *mutex;
    while (thread->mutexQueue.head) {
        mutex = func_020d6930(&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = 0;
        mutex->type = 0;
        func_020d6d60(&mutex->queue);
    }
}

#pragma thumb reset
