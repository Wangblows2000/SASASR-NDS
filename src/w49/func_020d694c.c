#include <nitro/types.h>
#include "w49/thread.h"

#pragma thumb on

void func_020d694c(W49Thread *thread) {
    W49Thread *cur;
    W49Thread *prev;
    W49Thread *head;
    prev = 0;
    head = data_02129708.info.list;
    cur = head;
    while (cur && cur->priority < thread->priority) {
        prev = cur;
        cur = cur->next;
    }
    if (!prev) {
        thread->next = head;
        data_02129708.info.list = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
}

#pragma thumb reset
