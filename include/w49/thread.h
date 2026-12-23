#ifndef W49_THREAD_H
#define W49_THREAD_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W49Thread W49Thread;
typedef struct { W49Thread *head; W49Thread *tail; } W49ThreadQueue;
typedef struct { W49Thread *prev; W49Thread *next; } W49ThreadLink;

struct W49Thread {
    u8 pad00[0x64];
    u32 state;          /* 0x64 */
    W49Thread *next;    /* 0x68 */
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

#ifdef __cplusplus
}
#endif
#endif

typedef struct W49Mutex {
    W49ThreadQueue queue;   /* 0x00 */
    W49Thread *thread;      /* 0x08 */
    u32 count : 24;         /* 0x0c */
    u32 type : 8;
    struct { struct W49Mutex *prev; struct W49Mutex *next; } link; /* 0x10 */
} W49Mutex;

#ifndef W49_THREAD_SYS
#define W49_THREAD_SYS
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*W49SwitchCb)(W49Thread *from, W49Thread *to);

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */
typedef struct {
    u16 isNeedRescheduling; /* 0x00 */
    u16 irqDepth;           /* 0x02 */
    W49Thread *current;     /* 0x04 */
    W49Thread *list;        /* 0x08 */
    W49SwitchCb switchCallback; /* 0x0c */
} W49ThreadInfo;

typedef struct {
    W49SwitchCb switchCallback; /* 0x00 */
    u32 rescheduleCount;        /* 0x04 */
    W49Thread **currentPtr;     /* 0x08 */
    u8 pad0c[0x10];
    W49ThreadInfo info;         /* 0x1c */
} W49ThreadSys;

extern W49ThreadSys OSi_SystemCallbackInSwitchThread;
extern W49ThreadInfo OSi_ThreadInfo;
#ifdef __cplusplus
}
#endif
#endif
