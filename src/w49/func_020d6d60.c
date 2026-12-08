#include <nitro/types.h>
#include "w49/thread.h"

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
W49Thread *func_020d68cc(W49ThreadQueue *queue);
void func_020d69b0(void);

#pragma thumb on

void func_020d6d60(W49ThreadQueue *queue) {
    u32 enabled = func_020d83fc();
    W49Thread *t;
    if (queue->head) {
        while (queue->head) {
            t = func_020d68cc(queue);
            t->state = 1;
            t->queue = 0;
            t->link.next = 0;
            t->link.prev = t->link.next;
        }
        queue->tail = 0;
        queue->head = 0;
        func_020d69b0();
    }
    func_020d8410(enabled);
}

#pragma thumb reset
