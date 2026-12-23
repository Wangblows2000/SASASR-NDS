#include <nitro/types.h>
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"

#pragma thumb on
void OS_InitMutex(OSMutex *p) {
    p->queue.tail = 0;
    p->queue.head = 0;
    p->thread = 0;
    p->count = 0;
    p->type = 0;
}
#pragma thumb reset

#ifndef W49_THREAD_SYS
#define W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OS_LockMutex(OSMutex *mutex) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *cur = (*(OSThreadInfo *)&OSi_ThreadInfo).current;
    for (;;) {
        if (OS_TryLockMutex((W49MutexRaw *)mutex)) {
            break;
        }
        cur->mutex = mutex;
        OS_SleepThread((s32)&mutex->queue);
        cur->mutex = 0;
    }
    OS_RestoreInterrupts(enabled);
}

void OS_UnlockMutex(s32 p0) {
    OSi_UnlockMutexCore((W49MutexRaw *)p0, 0x10000000);
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OSi_UnlockAllMutex(OSThread *thread) {
    OSMutex *mutex;
    while (thread->mutexQueue.head) {
        mutex = (OSMutex *)OSi_RemoveMutexLinkFromQueue((u8 *)&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = 0;
        mutex->type = 0;
        OS_WakeupThread(&mutex->queue);
    }
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#define W49_MUTEX_TYPE(m)  ((m)->state & 0xff000000)
#define W49_MUTEX_COUNT(m) ((m)->state & 0x00ffffff)
#define W49_MUTEX_SET_COUNT(m, c) ((m)->state = W49_MUTEX_TYPE(m) | ((c) & 0x00ffffff))

#pragma thumb on

BOOL OS_TryLockMutex(W49MutexRaw *mutex) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *cur = (*(OSThreadInfo *)&OSi_ThreadInfo).current;
    BOOL ret;
    if (mutex->thread == 0) {
        mutex->state = W49_MUTEX_COUNT(mutex) | 0x10000000;
        W49_MUTEX_SET_COUNT(mutex, mutex->state + 1);
        mutex->thread = cur;
        OSi_EnqueueTail((s32)cur, (u8 *)mutex);
        ret = TRUE;
    } else if (mutex->thread == cur) {
        W49_MUTEX_SET_COUNT(mutex, mutex->state + 1);
        ret = TRUE;
    } else {
        ret = FALSE;
    }
    OS_RestoreInterrupts(enabled);
    return ret;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OSi_UnlockMutexCore(W49MutexRaw *mutex, u32 type) {
    u32 enabled;
    BOOL unlocked;
    OSThread *cur;
    enabled = OS_DisableInterrupts();
    cur = (*(OSThreadInfo *)&OSi_ThreadInfo).current;
    unlocked = FALSE;
    if (type != 0 && type != W49_MUTEX_TYPE(mutex)) {
        OS_RestoreInterrupts(enabled);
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
        OS_RestoreInterrupts(enabled);
        return;
    }
    if (unlocked) {
        OSi_DequeueItem((s32)cur, (u8 *)mutex);
        mutex->thread = 0;
        mutex->state &= 0x00ffffff;
        OS_WakeupThread(&mutex->queue);
    }
    OS_RestoreInterrupts(enabled);
}

void OSi_EnqueueTail(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8c);
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x88) = (u32)p1;
    } else {
        *(u32 *)((u8 *)t0 + 0x10) = (u32)p1;
    }
    *(u32 *)((u8 *)p1 + 0x14) = t0;
    *(u32 *)((u8 *)p1 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x8c) = (u32)p1;
}

void OSi_DequeueItem(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x10);
    s32 t1 = *(u32 *)((u8 *)p1 + 0x14);
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x8c) = t1;
    } else {
        *(u32 *)((u8 *)t0 + 0x14) = t1;
    }
    if (t1 == 0) {
        *(u32 *)((u8 *)p0 + 0x88) = t0;
        return;
    }
    *(u32 *)((u8 *)t1 + 0x10) = t0;
}

#pragma thumb reset

