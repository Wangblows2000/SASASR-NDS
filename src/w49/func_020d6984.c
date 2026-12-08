#include <nitro/types.h>
#include "w49/thread.h"

#pragma thumb on

void func_020d6984(W49Thread *thread) {
    W49Thread *prev = 0;
    W49Thread *cur = data_02129708.info.list;
    while (cur && cur != thread) {
        prev = cur;
        cur = cur->next;
    }
    if (!prev) {
        data_02129708.info.list = thread->next;
    } else {
        prev->next = thread->next;
    }
}

#pragma thumb reset
