#include <nitro/types.h>
#include "w49/mutex.h"

void func_020d7454(W49Thread *thread, W49MutexRaw *mutex);

#pragma thumb on

BOOL func_020d7340(W49MutexRaw *mutex) {
    u32 enabled = func_020d83fc();
    W49Thread *cur = data_02129724.current;
    BOOL ret;
    if (mutex->thread == 0) {
        mutex->state = W49_MUTEX_COUNT(mutex) | 0x10000000;
        W49_MUTEX_SET_COUNT(mutex, mutex->state + 1);
        mutex->thread = cur;
        func_020d7454(cur, mutex);
        ret = TRUE;
    } else if (mutex->thread == cur) {
        W49_MUTEX_SET_COUNT(mutex, mutex->state + 1);
        ret = TRUE;
    } else {
        ret = FALSE;
    }
    func_020d8410(enabled);
    return ret;
}

#pragma thumb reset
