#ifndef LIBS_NITROSDK_OS_OS_THREAD_H
#define LIBS_NITROSDK_OS_OS_THREAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct CPContext CPContext;
typedef struct OSAlarm OSAlarm;
typedef struct OSArenaInfo OSArenaInfo;
typedef struct OSContext OSContext;
typedef struct OSIrqCallbackInfo OSIrqCallbackInfo;
typedef struct OSMutex OSMutex;
typedef struct OSMutexQueue OSMutexQueue;
typedef struct OSThread OSThread;
typedef struct OSThreadLink OSThreadLink;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct UnkStruct_020d6dc4 UnkStruct_020d6dc4;
typedef struct W49ThreadLink W49ThreadLink;
typedef struct W49ThreadLink_OSi_InsertLinkToQueue W49ThreadLink_OSi_InsertLinkToQueue;
typedef struct W49ThreadLink_OSi_RemoveSpecifiedLinkFromQueue W49ThreadLink_OSi_RemoveSpecifiedLinkFromQueue;
typedef struct W49ThreadLink_OSi_RemoveThreadFromList W49ThreadLink_OSi_RemoveThreadFromList;
typedef struct W49ThreadQueue W49ThreadQueue;
typedef struct W49ThreadQueue_OSi_InsertLinkToQueue W49ThreadQueue_OSi_InsertLinkToQueue;
typedef struct W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue;
typedef struct W49ThreadQueue_OSi_RemoveThreadFromList W49ThreadQueue_OSi_RemoveThreadFromList;
typedef struct W49Thread_OS_SetThreadPriority W49Thread_OS_SetThreadPriority;
typedef struct W49Thread_OSi_InsertLinkToQueue W49Thread_OSi_InsertLinkToQueue;
typedef struct W49Thread_OSi_RemoveSpecifiedLinkFromQueue W49Thread_OSi_RemoveSpecifiedLinkFromQueue;
typedef struct W49Thread_OSi_RemoveThreadFromList W49Thread_OSi_RemoveThreadFromList;

#define OSi_STACK_CHECKNUM_BOTTOM 0xfddb597d   /* at the high end of a stack (stackBottom - 8, IRQ: -4) */
#define OSi_STACK_CHECKNUM_TOP    0x7bf9dd5b   /* at the low end (stackTop) */
#define OS_THREAD_LAUNCHER_PRIORITY 16
#define OS_THREAD_PRIORITY_MAX      31     /* user range 0 (first) .. 31; the idle thread gets 32 after creation */

typedef enum OSThreadState {
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_TERMINATED = 2
} OSThreadState;

typedef enum OSMutexType {
    OS_MUTEX_TYPE_STD = 268435456,
    OS_MUTEX_TYPE_R = 536870912,
    OS_MUTEX_TYPE_W = 805306368
} OSMutexType;

typedef enum OSArenaId {
    OS_ARENA_MAIN = 0,
    OS_ARENA_MAIN_SUBPRIV = 1,
    OS_ARENA_MAINEX = 2,
    OS_ARENA_ITCM = 3,
    OS_ARENA_DTCM = 4,
    OS_ARENA_SHARED = 5,
    OS_ARENA_WRAM_MAIN = 6,
    OS_ARENA_WRAM_SUB = 7,
    OS_ARENA_WRAM_SUBPRIV = 8,
    OS_ARENA_MAX = 9
} OSArenaId;

struct OSThreadQueue {
    /* 000 */ OSThread *head;  /* 4 */
    /* 004 */ OSThread *tail;
};

struct CPContext {
    /* 000 */ u64 div_numer;
    /* 008 */ u64 div_denom;
    /* 010 */ u64 sqrt;
    /* 018 */ u16 div_mode;
    /* 01a */ u16 sqrt_mode;
};

struct OSContext {
    /* 000 */ u32 cpsr;  /* 1f, or 3f for a thumb entry; OSi_ExitThread_ArgSpecified sets 80 (IRQ off) */
    /* 004 */ u32 r[13];  /* r0..r12; r[0] = thread argument */
    /* 038 */ u32 sp;
    /* 03c */ u32 lr;  /* OS_ExitThread for a new thread */
    /* 040 */ u32 pc_plus4;
    /* 044 */ u32 sp_svc;
    /* 048 */ CPContext cp_context;
};

struct OSThreadLink {
    /* 000 */ OSThread *prev;  /* 4 */
    /* 004 */ OSThread *next;
};

struct OSMutexQueue {
    /* 000 */ OSMutex *head;  /* 4 */
    /* 004 */ OSMutex *tail;
};

typedef void (*OSThreadDestructor)(void *arg);

struct OSThread {
    /* 000 */ OSContext context;
    /* 064 */ OSThreadState state;  /* u32; the ITCM IRQ code reads it as u16 */
    /* 068 */ OSThread *next;  /* list of all threads, sorted by priority */
    /* 06c */ u32 id;
    /* 070 */ u32 priority;  /* smaller = runs first */
    /* 074 */ void *profiler;  /* set to 0 only */
    /* 078 */ OSThreadQueue *queue;  /* queue it sleeps in */
    /* 07c */ OSThreadLink link;  /* links in that queue: prev 7c, next 80 */
    /* 084 */ OSMutex *mutex;  /* mutex it waits for in OS_LockMutex */
    /* 088 */ OSMutexQueue mutexQueue;  /* mutexes it owns */
    /* 090 */ u32 stackTop;  /* lowest address */
    /* 094 */ u32 stackBottom;  /* highest address */
    /* 098 */ u32 stackWarningOffset;  /* set to 0 only */
    /* 09c */ OSThreadQueue joinQueue;  /* threads in OS_JoinThread */
    /* 0a4 */ void *specific[3];  /* [0] is the CPSSoc of the NitroWiFi stack (seg49) */
    /* 0b0 */ OSAlarm *alarmForSleep;  /* alarm of OS_Sleep */
    /* 0b4 */ OSThreadDestructor destructor;
    /* 0b8 */ void *userParameter;  /* not used here */
    /* 0bc */ u32 systemErrno;  /* not used here */
};

typedef void (*OSIrqFunction)(void);

struct OSArenaInfo {
    /* 000 */ void *lo[OS_ARENA_MAX];
    /* 024 */ void *hi[OS_ARENA_MAX];
    /* 048 */ u16 initialized;  /* not used here */
};

struct OSIrqCallbackInfo {
    /* 000 */ void (*func)(void *arg);  /* cleared before it is called (one shot) */
    /* 004 */ u32 enable;  /* not 0: leave the IRQ enabled after the callback */
    /* 008 */ void *arg;
};

typedef u32 OSIrqMask;

struct UnkStruct_020d6dc4 {
    u8 pad[0x64];
    u32 state;
    struct UnkStruct_020d6dc4 *next;
};

struct W49ThreadQueue { W49Thread_OS_SetThreadPriority *head; W49Thread_OS_SetThreadPriority *tail; };

struct W49ThreadLink { W49Thread_OS_SetThreadPriority *prev; W49Thread_OS_SetThreadPriority *next; };

struct W49Thread_OS_SetThreadPriority {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread_OS_SetThreadPriority *next;    /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    W49ThreadQueue *queue; /* 0x78 */
    W49ThreadLink link; /* 0x7c */
    struct W49Mutex *mutex;  /* 0x84 */
    struct { struct W49Mutex *head; struct W49Mutex *tail; } mutexQueue; /* 0x88 */
    u8 pad90[0x9c - 0x90];
    W49ThreadQueue joinQueue; /* 0x9c */
    u8 pada4[0xb0 - 0xa4];
    void *alarmForSleep;  /* 0xb0 */
    void (*destructor)(void *arg); /* 0xb4 */
};

struct W49ThreadQueue_OSi_InsertLinkToQueue { W49Thread_OSi_InsertLinkToQueue *head; W49Thread_OSi_InsertLinkToQueue *tail; };

struct W49ThreadLink_OSi_InsertLinkToQueue { W49Thread_OSi_InsertLinkToQueue *prev; W49Thread_OSi_InsertLinkToQueue *next; };

struct W49Thread_OSi_InsertLinkToQueue {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread_OSi_InsertLinkToQueue *next;    /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    W49ThreadQueue_OSi_InsertLinkToQueue *queue; /* 0x78 */
    W49ThreadLink_OSi_InsertLinkToQueue link; /* 0x7c */
    struct W49Mutex *mutex;  /* 0x84 */
    struct { struct W49Mutex *head; struct W49Mutex *tail; } mutexQueue; /* 0x88 */
    u8 pad90[0x9c - 0x90];
    W49ThreadQueue_OSi_InsertLinkToQueue joinQueue; /* 0x9c */
    u8 pada4[0xb0 - 0xa4];
    void *alarmForSleep;  /* 0xb0 */
    void (*destructor)(void *arg); /* 0xb4 */
};

struct W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue { W49Thread_OSi_RemoveSpecifiedLinkFromQueue *head; W49Thread_OSi_RemoveSpecifiedLinkFromQueue *tail; };

struct W49ThreadLink_OSi_RemoveSpecifiedLinkFromQueue { W49Thread_OSi_RemoveSpecifiedLinkFromQueue *prev; W49Thread_OSi_RemoveSpecifiedLinkFromQueue *next; };

struct W49Thread_OSi_RemoveSpecifiedLinkFromQueue {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread_OSi_RemoveSpecifiedLinkFromQueue *next;    /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue *queue; /* 0x78 */
    W49ThreadLink_OSi_RemoveSpecifiedLinkFromQueue link; /* 0x7c */
    struct W49Mutex *mutex;  /* 0x84 */
    struct { struct W49Mutex *head; struct W49Mutex *tail; } mutexQueue; /* 0x88 */
    u8 pad90[0x9c - 0x90];
    W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue joinQueue; /* 0x9c */
    u8 pada4[0xb0 - 0xa4];
    void *alarmForSleep;  /* 0xb0 */
    void (*destructor)(void *arg); /* 0xb4 */
};

struct W49ThreadQueue_OSi_RemoveThreadFromList { W49Thread_OSi_RemoveThreadFromList *head; W49Thread_OSi_RemoveThreadFromList *tail; };

struct W49ThreadLink_OSi_RemoveThreadFromList { W49Thread_OSi_RemoveThreadFromList *prev; W49Thread_OSi_RemoveThreadFromList *next; };

struct W49Thread_OSi_RemoveThreadFromList {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread_OSi_RemoveThreadFromList *next;    /* 0x68 */
    u32 id;             /* 0x6c */
    u32 priority;       /* 0x70 */
    void *profiler;     /* 0x74 */
    W49ThreadQueue_OSi_RemoveThreadFromList *queue; /* 0x78 */
    W49ThreadLink_OSi_RemoveThreadFromList link; /* 0x7c */
    struct W49Mutex *mutex;  /* 0x84 */
    struct { struct W49Mutex *head; struct W49Mutex *tail; } mutexQueue; /* 0x88 */
    u8 pad90[0x9c - 0x90];
    W49ThreadQueue_OSi_RemoveThreadFromList joinQueue; /* 0x9c */
    u8 pada4[0xb0 - 0xa4];
    void *alarmForSleep;  /* 0xb0 */
    void (*destructor)(void *arg); /* 0xb4 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 OSi_SystemCallbackInSwitchThread[];
extern u8 data_02129728[];
extern u8 OSi_IdleThread[];
extern u8 OSi_LauncherThread[];
extern u8 data_02129874[];

void OSi_GetUnusedThreadId(void);
void OSi_InsertLinkToQueue(W49ThreadQueue_OSi_InsertLinkToQueue *queue, W49Thread_OSi_InsertLinkToQueue *thread);
s32 OSi_RemoveLinkFromQueue(u8 *p0);
W49Thread_OSi_RemoveSpecifiedLinkFromQueue *OSi_RemoveSpecifiedLinkFromQueue(W49ThreadQueue_OSi_RemoveSpecifiedLinkFromQueue *queue, W49Thread_OSi_RemoveSpecifiedLinkFromQueue *thread);
s32 OSi_RemoveMutexLinkFromQueue(u8 *p0);
void OSi_InsertThreadToList(OSThread *thread);
void OSi_RemoveThreadFromList(W49Thread_OSi_RemoveThreadFromList *thread);
void OSi_RescheduleThread(void);
void OS_InitThread(void);
s32 OS_IsThreadAvailable(void);
void OS_CreateThread(OSThread *t, void (*func)(void *), u32 arg, u32 stack, u32 stackSize, u32 prio);
void OS_ExitThread(void);
void OSi_ExitThread_ArgSpecified(u8 *p0, s32 p1);
void OSi_ExitThread(void *arg);
void OSi_ExitThread_Destroy(void);
void OS_DestroyThread(u8 *p0);
void OSi_CancelThreadAlarmForSleep(s32 p0);
void OS_JoinThread(OSThread *thread);
s32 OS_IsThreadTerminated(u8 *p0);
void OS_SleepThread(s32 p0);
void OS_WakeupThread(OSThreadQueue *queue);
void OS_WakeupThreadDirect(u8 *p0);
UnkStruct_020d6dc4 *OS_SelectThread(void);
void OS_RescheduleThread(void);
void OS_YieldThread(void);
BOOL OS_SetThreadPriority(W49Thread_OS_SetThreadPriority *thread, u32 prio);
s32 OS_GetThreadPriority(u8 *p0);
void OS_Sleep(u32 msec);
void OSi_SleepAlarmCallback(u8 *p0);
s32 OS_SetSwitchThreadCallback(s32 p0);
void OSi_IdleThreadProc(void);
s32 OS_DisableScheduler(void);
s32 OS_EnableScheduler(void);
void OS_SetThreadDestructor(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_THREAD_H */
