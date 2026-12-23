#include <nitro/types.h>
#include "w49/thread.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_SleepThread(W49ThreadQueue *queue);

#pragma thumb on

void OS_JoinThread(W49Thread *thread) {
    u32 enabled = OS_DisableInterrupts();
    while (thread->state != 2) {
        OS_SleepThread(&thread->joinQueue);
    }
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
