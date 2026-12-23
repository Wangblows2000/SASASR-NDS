#include <nitro/types.h>
#include "w49/thread.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
W49Thread *OSi_RemoveLinkFromQueue(W49ThreadQueue *queue);
void OSi_RescheduleThread(void);

#pragma thumb on

void OS_WakeupThread(W49ThreadQueue *queue) {
    u32 enabled = OS_DisableInterrupts();
    W49Thread *t;
    if (queue->head) {
        while (queue->head) {
            t = OSi_RemoveLinkFromQueue(queue);
            t->state = 1;
            t->queue = 0;
            t->link.next = 0;
            t->link.prev = t->link.next;
        }
        queue->tail = 0;
        queue->head = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
