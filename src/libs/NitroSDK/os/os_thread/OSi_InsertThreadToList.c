#include <nitro/types.h>
#include "w49/thread.h"

#pragma thumb on

void OSi_InsertThreadToList(W49Thread *thread) {
    W49Thread *cur;
    W49Thread *prev;
    W49Thread *head;
    prev = 0;
    head = OSi_SystemCallbackInSwitchThread.info.list;
    cur = head;
    while (cur && cur->priority < thread->priority) {
        prev = cur;
        cur = cur->next;
    }
    if (!prev) {
        thread->next = head;
        OSi_SystemCallbackInSwitchThread.info.list = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
}

#pragma thumb reset
