#include <nitro/types.h>
#include "w49/thread.h"

#pragma thumb on

void OSi_InsertLinkToQueue(W49ThreadQueue *queue, W49Thread *thread) {
    W49Thread *next = queue->head;
    W49Thread *prev;
    while (next && next->priority <= thread->priority) {
        if (next == thread) {
            return;
        }
        next = next->link.next;
    }
    if (!next) {
        prev = queue->tail;
        if (!prev) {
            queue->head = thread;
        } else {
            prev->link.next = thread;
        }
        thread->link.prev = prev;
        thread->link.next = 0;
        queue->tail = thread;
    } else {
        prev = next->link.prev;
        if (!prev) {
            queue->head = thread;
        } else {
            prev->link.next = thread;
        }
        thread->link.prev = prev;
        thread->link.next = next;
        next->link.prev = thread;
    }
}

#pragma thumb reset
