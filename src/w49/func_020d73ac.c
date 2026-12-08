#include <nitro/types.h>
#include "w49/mutex.h"

void func_020d7474(W49Thread *thread, W49MutexRaw *mutex);

#pragma thumb on

void func_020d73ac(W49MutexRaw *mutex, u32 type) {
    u32 enabled;
    BOOL unlocked;
    W49Thread *cur;
    enabled = func_020d83fc();
    cur = data_02129724.current;
    unlocked = FALSE;
    if (type != 0 && type != W49_MUTEX_TYPE(mutex)) {
        func_020d8410(enabled);
        return;
    }
    switch (W49_MUTEX_TYPE(mutex)) {
    case 0x10000000:
    case 0x30000000:
        if (mutex->thread == cur) {
            W49_MUTEX_SET_COUNT(mutex, *(volatile u32 *)&mutex->state - 1);
            if (W49_MUTEX_COUNT(mutex) == 0) {
                unlocked = TRUE;
            }
        }
        break;
    case 0x20000000:
        W49_MUTEX_SET_COUNT(mutex, mutex->state - 1);
        if (W49_MUTEX_COUNT(mutex) == 0) {
            unlocked = TRUE;
        }
        break;
    default:
        func_020d8410(enabled);
        return;
    }
    if (unlocked) {
        func_020d7474(cur, mutex);
        mutex->thread = 0;
        mutex->state &= 0x00ffffff;
        func_020d6d60(&mutex->queue);
    }
    func_020d8410(enabled);
}

#pragma thumb reset
