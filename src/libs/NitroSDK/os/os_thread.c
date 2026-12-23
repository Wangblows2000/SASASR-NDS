#include <nitro/types.h>
#include "libs/NitroSDK/os/os_thread.h"
#include "engine/Graphics/Display.h"
#include "libs/NitroSDK/card/card_rom.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_arena.h"
#include "libs/NitroSDK/os/os_context.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/CPS/network.h"

typedef struct UnkStruct_02129708 UnkStruct_02129708;
typedef struct W49ThreadInfo_OS_SetThreadPriority W49ThreadInfo_OS_SetThreadPriority;
typedef struct W49ThreadInfo_OS_Sleep W49ThreadInfo_OS_Sleep;
typedef struct W49ThreadInfo_OSi_ExitThread W49ThreadInfo_OSi_ExitThread;
typedef struct W49ThreadInfo_OSi_InsertThreadToList W49ThreadInfo_OSi_InsertThreadToList;
typedef struct W49ThreadInfo_OSi_RemoveThreadFromList W49ThreadInfo_OSi_RemoveThreadFromList;
typedef struct W49ThreadLink_OS_Sleep W49ThreadLink_OS_Sleep;
typedef struct W49ThreadLink_OSi_ExitThread W49ThreadLink_OSi_ExitThread;
typedef struct W49ThreadLink_OSi_RescheduleThread W49ThreadLink_OSi_RescheduleThread;
typedef struct W49ThreadQueue_OSi_ExitThread W49ThreadQueue_OSi_ExitThread;
typedef struct W49ThreadQueue_OSi_RescheduleThread W49ThreadQueue_OSi_RescheduleThread;
typedef struct W49ThreadSys_OS_SetThreadPriority W49ThreadSys_OS_SetThreadPriority;
typedef struct W49ThreadSys_OS_Sleep W49ThreadSys_OS_Sleep;
typedef struct W49ThreadSys_OS_YieldThread W49ThreadSys_OS_YieldThread;
typedef struct W49ThreadSys_OSi_ExitThread W49ThreadSys_OSi_ExitThread;
typedef struct W49ThreadSys_OSi_InsertThreadToList W49ThreadSys_OSi_InsertThreadToList;
typedef struct W49ThreadSys_OSi_RemoveThreadFromList W49ThreadSys_OSi_RemoveThreadFromList;
typedef struct W49ThreadSys_OSi_RescheduleThread W49ThreadSys_OSi_RescheduleThread;
typedef struct W49Thread_OS_Sleep W49Thread_OS_Sleep;
typedef struct W49Thread_OSi_ExitThread W49Thread_OSi_ExitThread;
typedef struct W49Thread_OSi_RescheduleThread W49Thread_OSi_RescheduleThread;

struct UnkStruct_02129708 { u8 pad[0x24]; UnkStruct_020d6dc4 *list; };

typedef void (*W49SwitchCb_OS_SetThreadPriority)(W49Thread_OS_SetThreadPriority *from, W49Thread_OS_SetThreadPriority *to);

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */
struct W49ThreadInfo_OS_SetThreadPriority {
    u16 isNeedRescheduling; /* 0x00 */
    u16 irqDepth;           /* 0x02 */
    W49Thread_OS_SetThreadPriority *current;     /* 0x04 */
    W49Thread_OS_SetThreadPriority *list;        /* 0x08 */
    W49SwitchCb_OS_SetThreadPriority switchCallback; /* 0x0c */
};

struct W49ThreadSys_OS_SetThreadPriority {
    W49SwitchCb_OS_SetThreadPriority switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    W49Thread_OS_SetThreadPriority **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    W49ThreadInfo_OS_SetThreadPriority info;         /* 0x1c */
};

struct W49ThreadLink_OS_Sleep { W49Thread_OS_Sleep *prev; W49Thread_OS_Sleep *next; };

struct W49Thread_OS_Sleep {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread_OS_Sleep *next;    /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    OSThreadQueue *queue; /* 0x78 */
    W49ThreadLink_OS_Sleep link; /* 0x7c */
    struct W49Mutex *mutex;  /* 0x84 */
    struct { struct W49Mutex *head; struct W49Mutex *tail; } mutexQueue; /* 0x88 */
    u8 pad90[0x9c - 0x90];
    OSThreadQueue joinQueue; /* 0x9c */
    u8 pada4[0xb0 - 0xa4];
    void *alarmForSleep;  /* 0xb0 */
    void (*destructor)(void *arg); /* 0xb4 */
};

typedef void (*W49SwitchCb_OS_Sleep)(W49Thread_OS_Sleep *from, W49Thread_OS_Sleep *to);

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */
struct W49ThreadInfo_OS_Sleep {
    u16 isNeedRescheduling; /* 0x00 */
    u16 irqDepth;           /* 0x02 */
    W49Thread_OS_Sleep *current;     /* 0x04 */
    W49Thread_OS_Sleep *list;        /* 0x08 */
    W49SwitchCb_OS_Sleep switchCallback; /* 0x0c */
};

struct W49ThreadSys_OS_Sleep {
    W49SwitchCb_OS_Sleep switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    W49Thread_OS_Sleep **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    W49ThreadInfo_OS_Sleep info;         /* 0x1c */
};

typedef void (*W49SwitchCb_OS_YieldThread)(OSThread *from, OSThread *to);

struct W49ThreadSys_OS_YieldThread {
    W49SwitchCb_OS_YieldThread switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    OSThread **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    OSThreadInfo info;         /* 0x1c */
};

struct W49ThreadQueue_OSi_ExitThread { W49Thread_OSi_ExitThread *head; W49Thread_OSi_ExitThread *tail; };

struct W49ThreadLink_OSi_ExitThread { W49Thread_OSi_ExitThread *prev; W49Thread_OSi_ExitThread *next; };

struct W49Thread_OSi_ExitThread {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread_OSi_ExitThread *next;    /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    W49ThreadQueue_OSi_ExitThread *queue; /* 0x78 */
    W49ThreadLink_OSi_ExitThread link; /* 0x7c */
    struct W49Mutex *mutex;  /* 0x84 */
    struct { struct W49Mutex *head; struct W49Mutex *tail; } mutexQueue; /* 0x88 */
    u8 pad90[0x9c - 0x90];
    W49ThreadQueue_OSi_ExitThread joinQueue; /* 0x9c */
    u8 pada4[0xb0 - 0xa4];
    void *alarmForSleep;  /* 0xb0 */
    void (*destructor)(void *arg); /* 0xb4 */
};

typedef void (*W49SwitchCb_OSi_ExitThread)(W49Thread_OSi_ExitThread *from, W49Thread_OSi_ExitThread *to);

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */
struct W49ThreadInfo_OSi_ExitThread {
    u16 isNeedRescheduling; /* 0x00 */
    u16 irqDepth;           /* 0x02 */
    W49Thread_OSi_ExitThread *current;     /* 0x04 */
    W49Thread_OSi_ExitThread *list;        /* 0x08 */
    W49SwitchCb_OSi_ExitThread switchCallback; /* 0x0c */
};

struct W49ThreadSys_OSi_ExitThread {
    W49SwitchCb_OSi_ExitThread switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    W49Thread_OSi_ExitThread **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    W49ThreadInfo_OSi_ExitThread info;         /* 0x1c */
};

typedef void (*W49SwitchCb_OSi_InsertThreadToList)(OSThread *from, OSThread *to);

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */
struct W49ThreadInfo_OSi_InsertThreadToList {
    u16 isNeedRescheduling; /* 0x00 */
    u16 irqDepth;           /* 0x02 */
    OSThread *current;     /* 0x04 */
    OSThread *list;        /* 0x08 */
    W49SwitchCb_OSi_InsertThreadToList switchCallback; /* 0x0c */
};

struct W49ThreadSys_OSi_InsertThreadToList {
    W49SwitchCb_OSi_InsertThreadToList switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    OSThread **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    W49ThreadInfo_OSi_InsertThreadToList info;         /* 0x1c */
};

typedef void (*W49SwitchCb_OSi_RemoveThreadFromList)(W49Thread_OSi_RemoveThreadFromList *from, W49Thread_OSi_RemoveThreadFromList *to);

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */
struct W49ThreadInfo_OSi_RemoveThreadFromList {
    u16 isNeedRescheduling; /* 0x00 */
    u16 irqDepth;           /* 0x02 */
    W49Thread_OSi_RemoveThreadFromList *current;     /* 0x04 */
    W49Thread_OSi_RemoveThreadFromList *list;        /* 0x08 */
    W49SwitchCb_OSi_RemoveThreadFromList switchCallback; /* 0x0c */
};

struct W49ThreadSys_OSi_RemoveThreadFromList {
    W49SwitchCb_OSi_RemoveThreadFromList switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    W49Thread_OSi_RemoveThreadFromList **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    W49ThreadInfo_OSi_RemoveThreadFromList info;         /* 0x1c */
};

struct W49ThreadQueue_OSi_RescheduleThread { W49Thread_OSi_RescheduleThread *head; W49Thread_OSi_RescheduleThread *tail; };

struct W49ThreadLink_OSi_RescheduleThread { W49Thread_OSi_RescheduleThread *prev; W49Thread_OSi_RescheduleThread *next; };

struct W49Thread_OSi_RescheduleThread {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread_OSi_RescheduleThread *next;    /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    W49ThreadQueue_OSi_RescheduleThread *queue; /* 0x78 */
    W49ThreadLink_OSi_RescheduleThread link; /* 0x7c */
    struct W49Mutex *mutex;  /* 0x84 */
    struct { struct W49Mutex *head; struct W49Mutex *tail; } mutexQueue; /* 0x88 */
    u8 pad90[0x9c - 0x90];
    W49ThreadQueue_OSi_RescheduleThread joinQueue; /* 0x9c */
    u8 pada4[0xb0 - 0xa4];
    void *alarmForSleep;  /* 0xb0 */
    void (*destructor)(void *arg); /* 0xb4 */
};

typedef void (*W49SwitchCb_OSi_RescheduleThread)(W49Thread_OSi_RescheduleThread *from, W49Thread_OSi_RescheduleThread *to);

struct W49ThreadSys_OSi_RescheduleThread {
    W49SwitchCb_OSi_RescheduleThread switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    W49Thread_OSi_RescheduleThread **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    OSThreadInfo info;         /* 0x1c */
};

#pragma thumb on

void OSi_GetUnusedThreadId(void) {
    *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x18) = (*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x18) + 0x1);
}

#pragma thumb reset

#ifndef W49_THREAD_SYS
#define W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OSi_InsertLinkToQueue(W49ThreadQueue_OSi_InsertLinkToQueue *queue, W49Thread_OSi_InsertLinkToQueue *thread) {
    W49Thread_OSi_InsertLinkToQueue *next = queue->head;
    W49Thread_OSi_InsertLinkToQueue *prev;
    while (next && next->priority <= thread->priority) {
        if (next == thread) {
            return;
        }
        next = next->link.next;
    }
    if (!next) {
        prev = queue->tail;
        if (!prev) {
            queue->head = thread;
        } else {
            prev->link.next = thread;
        }
        thread->link.prev = prev;
        thread->link.next = 0;
        queue->tail = thread;
    } else {
        prev = next->link.prev;
        if (!prev) {
            queue->head = thread;
        } else {
            prev->link.next = thread;
        }
        thread->link.prev = prev;
        thread->link.next = next;
        next->link.prev = thread;
    }
}

s32 OSi_RemoveLinkFromQueue(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        s32 t1 = *(u32 *)(t0 + 0x80);
        *(u32 *)p0 = t1;
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x7c) = 0;
        } else {
            *(u32 *)((u8 *)p0 + 0x4) = 0;
            *(u32 *)((u8 *)t0 + 0x78) = 0;
        }
    }
    return t0;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

W49Thread_OSi_RemoveSpecifiedLinkFromQueue *OSi_RemoveSpecifiedLinkFromQueue(W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue *queue, W49Thread_OSi_RemoveSpecifiedLinkFromQueue *thread) {
    W49Thread_OSi_RemoveSpecifiedLinkFromQueue *cur;
    W49Thread_OSi_RemoveSpecifiedLinkFromQueue *next;
    W49Thread_OSi_RemoveSpecifiedLinkFromQueue *prev;
    W49Thread_OSi_RemoveSpecifiedLinkFromQueue *head;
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

s32 OSi_RemoveMutexLinkFromQueue(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x10);
        *(u32 *)p0 = t1;
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x14) = 0;
        } else {
            *(u32 *)((u8 *)p0 + 0x4) = 0;
        }
    }
    return t0;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

#endif

#pragma thumb on

void OSi_InsertThreadToList(OSThread *thread) {
    OSThread *cur;
    OSThread *prev;
    OSThread *head;
    prev = 0;
    head = (*(W49ThreadSys_OSi_InsertThreadToList *)OSi_SystemCallbackInSwitchThread).info.list;
    cur = head;
    while (cur && cur->priority < thread->priority) {
        prev = cur;
        cur = cur->next;
    }
    if (!prev) {
        thread->next = head;
        (*(W49ThreadSys_OSi_InsertThreadToList *)OSi_SystemCallbackInSwitchThread).info.list = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

#endif

#pragma thumb on

void OSi_RemoveThreadFromList(W49Thread_OSi_RemoveThreadFromList *thread) {
    W49Thread_OSi_RemoveThreadFromList *prev = 0;
    W49Thread_OSi_RemoveThreadFromList *cur = (*(W49ThreadSys_OSi_RemoveThreadFromList *)OSi_SystemCallbackInSwitchThread).info.list;
    while (cur && cur != thread) {
        prev = cur;
        cur = cur->next;
    }
    if (!prev) {
        (*(W49ThreadSys_OSi_RemoveThreadFromList *)OSi_SystemCallbackInSwitchThread).info.list = thread->next;
    } else {
        prev->next = thread->next;
    }
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OSi_RescheduleThread(void) {
    W49Thread_OSi_RescheduleThread *cur;
    W49Thread_OSi_RescheduleThread *next;
    OSThreadInfo *info;
    if ((*(W49ThreadSys_OSi_RescheduleThread *)OSi_SystemCallbackInSwitchThread).rescheduleCount != 0) {
        return;
    }
    info = (OSThreadInfo *)&OSi_ThreadInfo;
    if ((*(W49ThreadSys_OSi_RescheduleThread *)OSi_SystemCallbackInSwitchThread).info.irqDepth != 0 || OS_GetProcMode() == 0x12) {
        info->isNeedRescheduling = TRUE;
        return;
    }
    cur = *(*(W49ThreadSys_OSi_RescheduleThread *)OSi_SystemCallbackInSwitchThread).currentPtr;
    next = (W49Thread_OSi_RescheduleThread *)OS_SelectThread();
    if (cur == next || !next) {
        return;
    }
    if (cur->state != 2 && OS_SaveContext(cur)) {
        return;
    }
    if ((*(W49ThreadSys_OSi_RescheduleThread *)OSi_SystemCallbackInSwitchThread).switchCallback) {
        (*(W49ThreadSys_OSi_RescheduleThread *)OSi_SystemCallbackInSwitchThread).switchCallback(cur, next);
    }
    if (info->switchCallback) {
        info->switchCallback((OSThread *)cur, (OSThread *)next);
    }
    (*(W49ThreadSys_OSi_RescheduleThread *)OSi_SystemCallbackInSwitchThread).info.current = (OSThread *)next;
    OS_LoadContext(next);
}

#pragma thumb reset

// asm: thumb OS_InitThread-style setup; link-time stack-size constants in pool (0, 0x027e01a0, no reloc)

#pragma thumb on

asm void OS_InitThread(void) {
    push {r4, lr}
    sub sp, #8
    ldr r0, =OSi_SystemCallbackInSwitchThread
    ldr r1, [r0, #0xc]
    cmp r1, #0
    bne @end
    mov r3, #1
    ldr r1, =data_02129728
    str r3, [r0, #0xc]
    str r1, [r0, #8]
    ldr r1, =OSi_LauncherThread
    mov r2, #0x10
    str r2, [r1, #0x70]
    mov r2, #0
    str r2, [r1, #0x6c]
    str r3, [r1, #0x64]
    str r2, [r1, #0x68]
    str r2, [r1, #0x74]
    ldr r2, =0x0
    str r1, [r0, #0x24]
    str r1, [r0, #0x20]
    cmp r2, #0
    bgt @pos
    ldr r0, =0x027e01a0
    b @have
@pos:
    mov r0, #0xfe
    ldr r1, =OS_IRQTable
    lsl r0, r0, #6
    add r1, r1, r0
    ldr r0, =0x800
    sub r0, r1, r0
@have:
    sub r3, r0, r2
    mov r0, #0xfe
    ldr r1, =OS_IRQTable
    lsl r0, r0, #6
    add r1, r1, r0
    ldr r0, =0x800
    sub r2, r1, r0
    ldr r0, =data_02129874
    ldr r1, =0xfddb597d
    str r2, [r0, #0x14]
    str r3, [r0, #0x10]
    mov r3, #0
    str r3, [r0, #0x18]
    sub r2, #8
    str r1, [r2]
    ldr r2, =0x7bf9dd5b
    ldr r1, [r0, #0x10]
    str r2, [r1]
    str r3, [r0, #0x20]
    str r3, [r0, #0x1c]
    ldr r0, =OSi_SystemCallbackInSwitchThread
    ldr r1, =OSi_ThreadInfo
    strh r3, [r0, #0x1c]
    strh r3, [r0, #0x1e]
    ldr r0, =0x02ffffa0
    str r1, [r0]
    mov r0, #0
    bl OS_SetSwitchThreadCallback
    mov r0, #0xc8
    str r0, [sp]
    mov r0, #0x1f
    ldr r4, =OSi_IdleThread
    str r0, [sp, #4]
    ldr r1, =OSi_IdleThreadProc
    ldr r3, =OSi_Initialized
    add r0, r4, #0
    mov r2, #0
    bl OS_CreateThread
    mov r0, #0x20
    str r0, [r4, #0x70]
    mov r0, #1
    str r0, [r4, #0x64]
@end:
    add sp, #8
    pop {r4, pc}
}

s32 OS_IsThreadAvailable(void) {
    return *(u32 *)OSi_IsThreadInitialized;
}

void OS_CreateThread(OSThread *t, void (*func)(void *), u32 arg, u32 stack, u32 stackSize, u32 prio) {
    u32 e;
    u32 lo;
    u32 id;

    e = OS_DisableInterrupts();
    id = ((u32 (*)(void))OSi_GetUnusedThreadId)();
    t->priority = prio;
    t->id = id;
    t->state = 0;
    t->profiler = 0;
    OSi_InsertThreadToList(t);
    t->stackBottom = stack;
    lo = stack - stackSize;
    t->stackTop = lo;
    t->stackWarningOffset = 0;
    *(u32 *)(stack - 8) = 0xfddb597d;
    *(u32 *)t->stackTop = 0x7bf9dd5b;
    t->joinQueue.tail = 0;
    t->joinQueue.head = 0;
    OS_InitContext(t, (u32)func, stack - 8);
    t->context.r[0] = arg;
    t->context.lr = (u32)OS_ExitThread;
    MIi_CpuClear32(0, (void *)(lo + 4), stackSize - 12);
    t->mutex = 0;
    t->mutexQueue.head = 0;
    t->mutexQueue.tail = 0;
    OS_SetThreadDestructor((s32)t, 0);
    t->link.next = 0;
    t->queue = 0;
    t->link.prev = 0;
    MIi_CpuClear32(0, ((u32 *)&t->specific), 0xc);
    t->alarmForSleep = 0;
    OS_RestoreInterrupts(e);
}

void OS_ExitThread(void) {
    OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified((u8 *)*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x20), 0);
}

void OSi_ExitThread_ArgSpecified(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x14);
    if (t0 != 0) {
        OS_InitContext(p0, (u32)OSi_ExitThread, t0);
        s32 t1 = *(u32 *)p0;
        *(u32 *)p0 = (0x80 | *(u32 *)p0);
        *(u32 *)((u8 *)p0 + 0x64) = 1;
        *(u32 *)((u8 *)p0 + 0x4) = p1;
        ((s32 (*)())OS_LoadContext)(p0, t1);
        return;
    }
    OSi_ExitThread((void *)p1);
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

#endif

#pragma thumb on

void OSi_ExitThread(void *arg) {
    W49Thread_OSi_ExitThread *cur = *(*(W49ThreadSys_OSi_ExitThread *)OSi_SystemCallbackInSwitchThread).currentPtr;
    void (*dtor)(void *) = cur->destructor;
    if (dtor) {
        cur->destructor = 0;
        dtor(arg);
        OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}

void OSi_ExitThread_Destroy(void) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x8);
    ((s32 (*)())OS_DisableScheduler)(*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x8));
    OSi_UnlockAllMutex((OSThread *)t0);
    s32 t1 = *(u32 *)((u8 *)t0 + 0x78);
    if (t1 != 0) {
        OSi_RemoveSpecifiedLinkFromQueue((W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue *)t1, (W49Thread_OSi_RemoveSpecifiedLinkFromQueue *)t0);
    }
    OSi_RemoveThreadFromList((W49Thread_OSi_RemoveThreadFromList *)t0);
    *(u32 *)((u8 *)t0 + 0x64) = 2;
    OS_WakeupThread((OSThreadQueue *)(t0 + 0x9c));
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_Terminate();
}

void OS_DestroyThread(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x20);
    if (t1 == (s32)p0) {
        ((s32 (*)())OSi_ExitThread_Destroy)(t1);
    }
    OS_DisableScheduler();
    OSi_UnlockAllMutex((OSThread *)p0);
    OSi_CancelThreadAlarmForSleep((s32)p0);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x78);
    if (t2 != 0) {
        OSi_RemoveSpecifiedLinkFromQueue((W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue *)t2, (W49Thread_OSi_RemoveSpecifiedLinkFromQueue *)p0);
    }
    OSi_RemoveThreadFromList((W49Thread_OSi_RemoveThreadFromList *)p0);
    *(u32 *)((u8 *)p0 + 0x64) = 2;
    OS_WakeupThread((OSThreadQueue *)((u8 *)p0 + 0x9c));
    OS_EnableScheduler();
    OS_RestoreInterrupts(t0);
    OS_RescheduleThread();
}

void OSi_CancelThreadAlarmForSleep(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xb0);
    if (t0 != 0) {
        OS_CancelAlarm((u8 *)t0);
    }
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OS_JoinThread(OSThread *thread) {
    u32 enabled = OS_DisableInterrupts();
    while (thread->state != 2) {
        OS_SleepThread((s32)&thread->joinQueue);
    }
    OS_RestoreInterrupts(enabled);
}

s32 OS_IsThreadTerminated(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x64) == 2) {
        return 1;
    }
    return 0;
}

void OS_SleepThread(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x8);
    if ((s32)p0 != 0) {
        *(u32 *)((u8 *)t1 + 0x78) = p0;
        OSi_InsertLinkToQueue((W49ThreadQueue_OSi_InsertLinkToQueue *)p0, (W49Thread_OSi_InsertLinkToQueue *)t1);
    }
    *(u32 *)((u8 *)t1 + 0x64) = 0;
    ((s32 (*)())OSi_RescheduleThread)(0);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OS_WakeupThread(OSThreadQueue *queue) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *t;
    if (queue->head) {
        while (queue->head) {
            t = (OSThread *)OSi_RemoveLinkFromQueue((u8 *)queue);
            t->state = 1;
            t->queue = 0;
            t->link.next = 0;
            t->link.prev = t->link.next;
        }
        queue->tail = 0;
        queue->head = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
}

void OS_WakeupThreadDirect(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0x64) = 1;
    ((s32 (*)())OSi_RescheduleThread)(1);
    OS_RestoreInterrupts(t0);
}

UnkStruct_020d6dc4 *OS_SelectThread(void) {
    UnkStruct_020d6dc4 *p;
    for (p = (*(UnkStruct_02129708 *)OSi_SystemCallbackInSwitchThread).list; p != 0 && p->state != 1; p = p->next)
        ;
    return p;
}

void OS_RescheduleThread(void) {
    s32 t0 = OS_DisableInterrupts();
    OSi_RescheduleThread();
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

void OS_YieldThread(void) {
    OSThread *lastSame;
    s32 count;
    OSThread *cur;
    OSThread *prevOfCur;
    OSThread *t;
    OSThread *prev;
    u32 enabled;
    cur = (*(W49ThreadSys_OS_YieldThread *)OSi_SystemCallbackInSwitchThread).info.current;
    prevOfCur = 0;
    lastSame = 0;
    count = 0;
    enabled = OS_DisableInterrupts();
    t = (*(W49ThreadSys_OS_YieldThread *)OSi_SystemCallbackInSwitchThread).info.list;
    prev = 0;
    while (t) {
        if (t == cur) {
            prevOfCur = prev;
        }
        if (cur->priority == t->priority) {
            lastSame = t;
            count++;
        }
        prev = t;
        t = t->next;
    }
    if (count <= 1 || lastSame == cur) {
        OS_RestoreInterrupts(enabled);
        return;
    }
    if (!prevOfCur) {
        (*(W49ThreadSys_OS_YieldThread *)OSi_SystemCallbackInSwitchThread).info.list = cur->next;
    } else {
        prevOfCur->next = cur->next;
    }
    cur->next = lastSame->next;
    lastSame->next = cur;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

#endif

#pragma thumb on

BOOL OS_SetThreadPriority(W49Thread_OS_SetThreadPriority *thread, u32 prio) {
    W49Thread_OS_SetThreadPriority *t = (*(W49ThreadSys_OS_SetThreadPriority *)OSi_SystemCallbackInSwitchThread).info.list;
    W49Thread_OS_SetThreadPriority *prev = 0;
    u32 enabled = OS_DisableInterrupts();
    while (t && t != thread) {
        prev = t;
        t = t->next;
    }
    if (!t || t == &(*(W49Thread_OS_SetThreadPriority *)OSi_IdleThread)) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    if (t->priority != prio) {
        if (!prev) {
            (*(W49ThreadSys_OS_SetThreadPriority *)OSi_SystemCallbackInSwitchThread).info.list = thread->next;
        } else {
            prev->next = thread->next;
        }
        thread->priority = prio;
        OSi_InsertThreadToList((OSThread *)thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

s32 OS_GetThreadPriority(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x70);
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

#endif

#pragma thumb on

void OS_Sleep(u32 msec) {
    OSiAlarm alarm;
    W49Thread_OS_Sleep *cur;
    u32 enabled;
    OS_CreateAlarm((u8 *)&alarm);
    cur = *(*(W49ThreadSys_OS_Sleep *)OSi_SystemCallbackInSwitchThread).currentPtr;
    enabled = OS_DisableInterrupts();
    cur->alarmForSleep = &alarm;
    OS_SetAlarm(&alarm, ((u64)msec * 0x82eaULL) / 64, ((void (*)(void *))OSi_SleepAlarmCallback), &cur);
    while (cur != 0) {
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(enabled);
}

void OSi_SleepAlarmCallback(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)p0 = 0;
    *(u32 *)(t0 + 0xb0) = 0;
    ((s32 (*)())OS_WakeupThreadDirect)(t0, 0, t0);
}

s32 OS_SetSwitchThreadCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x28);
    *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x28) = p0;
    ((s32 (*)())OS_RestoreInterrupts)(t0, OSi_SystemCallbackInSwitchThread);
    return t1;
}

void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    for (;;)
        OS_Halt();
}

s32 OS_DisableScheduler(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x4);
    s32 v2 = -1;
    s32 v3;
    if ((u32)t1 < (u32)-1) {
        *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x4) = (t1 + 0x1);
        v2 = (t1 + 0x1);
        v3 = t1;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0, v2);
    return v3;
}

s32 OS_EnableScheduler(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x4);
    s32 v2 = 0;
    if (t1 != 0) {
        *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x4) = (t1 - 0x1);
        v2 = t1;
    }
    OS_RestoreInterrupts(t0);
    return v2;
}

void OS_SetThreadDestructor(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0xb4) = p1;
}

#pragma thumb reset

