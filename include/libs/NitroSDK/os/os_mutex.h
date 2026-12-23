#ifndef LIBS_NITROSDK_OS_OS_MUTEX_H
#define LIBS_NITROSDK_OS_OS_MUTEX_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct OSMutex OSMutex;
typedef struct OSMutexLink OSMutexLink;
typedef struct OSThread OSThread;
typedef struct OSThreadInfo OSThreadInfo;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct W49MutexRaw W49MutexRaw;

struct OSMutexLink {
    /* 000 */ OSMutex *next;  /* 4 */
    /* 004 */ OSMutex *prev;
};

struct OSMutex {
    /* 000 */ OSThreadQueue queue;  /* threads waiting for it */
    /* 008 */ OSThread *thread;  /* owner, 0 = free */
    /* 00c */ u32 count : 24;  /* lock depth */
    /* 00c */ u32 type : 8;  /* OSMutexType >> 24, 0 while free */
    /* 010 */ OSMutexLink link;  /* in OSThread.mutexQueue: next 10, prev 14 */
};

typedef void (*OSSwitchThreadCallback)(OSThread *from, OSThread *to);

struct OSThreadInfo {
    /* 000 */ u16 isNeedRescheduling;  /* set when a reschedule was asked for inside an IRQ */
    /* 002 */ u16 irqDepth;
    /* 004 */ OSThread *current;
    /* 008 */ OSThread *list;
    /* 00c */ OSSwitchThreadCallback switchCallback;
};

/* Same layout as W49Mutex, with the count/type word accessed raw. */
struct W49MutexRaw {
    OSThreadQueue queue;   /* 0x00 */
    OSThread *thread;      /* 0x08 */
    u32 state;              /* 0x0c: count in bits 0-23, type in 24-31 */
};

#ifdef __cplusplus
extern "C" {
#endif

void OS_InitMutex(OSMutex *p);
void OS_LockMutex(OSMutex *mutex);
void OS_UnlockMutex(s32 p0);
void OSi_UnlockAllMutex(OSThread *thread);
BOOL OS_TryLockMutex(W49MutexRaw *mutex);
void OSi_UnlockMutexCore(W49MutexRaw *mutex, u32 type);
void OSi_EnqueueTail(s32 p0, u8 *p1);
void OSi_DequeueItem(s32 p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_MUTEX_H */
