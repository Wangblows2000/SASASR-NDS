#include <nitro/types.h>
#include "w49/thread.h"

#pragma thumb on

void OSi_RemoveThreadFromList(W49Thread *thread) {
    W49Thread *prev = 0;
    W49Thread *cur = OSi_SystemCallbackInSwitchThread.info.list;
    while (cur && cur != thread) {
        prev = cur;
        cur = cur->next;
    }
    if (!prev) {
        OSi_SystemCallbackInSwitchThread.info.list = thread->next;
    } else {
        prev->next = thread->next;
    }
}

#pragma thumb reset
