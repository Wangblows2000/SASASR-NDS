#include <nitro/types.h>
#include "w49/thread.h"

#pragma thumb on

W49Thread *OSi_RemoveSpecifiedLinkFromQueue(W49ThreadQueue *queue, W49Thread *thread) {
    W49Thread *cur;
    W49Thread *next;
    W49Thread *prev;
    W49Thread *head;
    head = queue->head;
    cur = head;
    while (cur) {
        next = cur->link.next;
        if (cur == thread) {
            prev = cur->link.prev;
            if (head == cur) {
                queue->head = next;
            } else {
                prev->link.next = next;
            }
            if (queue->tail == cur) {
                queue->tail = prev;
            } else {
                next->link.prev = prev;
            }
            break;
        }
        cur = next;
    }
    return cur;
}

#pragma thumb reset
