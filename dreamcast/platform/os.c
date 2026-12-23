/* Operating system interface (OS_*, DC_*, IC_*) on KallistiOS.
 *
 * Threads: game threads take turns as on the original single CPU. Each one is a KOS thread, but only
 * the thread in `sCurrent` runs game code; the others wait. The turn passes on in the calls that
 * could switch threads before (sleep, yield, wake-up, vblank wait) and while a file is read.
 *
 * Vblank: a KOS interrupt handler counts. The game's own vblank handler runs synchronously in the
 * main thread, from OS_WaitVBlankIntr and from the other waiting calls, followed by the end of the
 * frame. It can therefore never interrupt game code.
 *
 * All waiting uses one KOS wait object, sEvent. Everything that could end a wait wakes it, and each
 * waiter checks its own condition. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <kos/genwait.h>
#include <dc/flashrom.h>
#include <dc/vblank.h>
#include <dc/sound/sound.h>
#include <unistd.h>
#include "dc_notice.h"

/* The game's heaps take 0x2b2c00 bytes of the main arena, whatever its size is. */
#define MAIN_ARENA_SIZE 0x300000
#define ITCM_ARENA_SIZE 0x8000   /* work memory of the movie decoder */
#define DTCM_ARENA_SIZE 0x3000
#define MAX_TASKS 8
#define MAX_ALARMS 8
#define LOAD_FRAME_INTERVAL 4    /* vblanks between pictures while files are loading */
#define TASK_STACK_SIZE 0x8000

extern bool dc_frame_open;       /* video.c: 3D for the next picture is being submitted */

u8 dc_shared[0x1000] __attribute__((aligned(32)));

#define SHARED32(a) (*(vu32 *)DSSHARED(a))
#define SHARED16(a) (*(vu16 *)DSSHARED(a))
#define REG16(a) (*(vu16 *)DSREG(a))

/* --- interrupts ------------------------------------------------------------------------------- */

typedef void (*IrqFunction)(void);
static IrqFunction sIrqFunction[32];
static u32 sIrqMask;

u32 OS_DisableInterrupts(void) { return irq_disable(); }

u32 OS_EnableInterrupts(void)
{
    u32 old = irq_disable();
    irq_enable();
    return old;
}

u32 OS_RestoreInterrupts(u32 state)
{
    u32 old = irq_disable();
    irq_restore(state);
    return old;
}

static bool interrupts_on(void)
{
    u32 old = irq_disable();
    irq_restore(old);
    return (old & 0xf0) == 0;
}

void OS_SetIrqFunction(u32 mask, IrqFunction fn)
{
    for (int i = 0; i < 32; i++) {
        if (mask >> i & 1) sIrqFunction[i] = fn;
    }
}

IrqFunction OS_GetIrqFunction(u32 mask)
{
    return mask != 0 ? sIrqFunction[__builtin_ctzl(mask)] : NULL;
}

s32 OS_EnableIrqMask(s32 mask)
{
    s32 old = sIrqMask;
    sIrqMask |= mask;
    return old;
}

s32 OS_DisableIrqMask(s32 mask)
{
    s32 old = sIrqMask;
    sIrqMask &= ~mask;
    return old;
}

s32 OS_SetIrqMask(s32 mask)
{
    s32 old = sIrqMask;
    sIrqMask = mask;
    return old;
}

s32 OS_ResetRequestIrqMask(s32 mask) { (void)mask; return 0; }

/* --- threads ------------------------------------------------------------------------------------- */

enum { THREAD_WAITING, THREAD_READY, THREAD_TERMINATED };

typedef struct OSThread OSThread;
typedef struct { OSThread *head, *tail; } OSThreadQueue;

struct OSThread {               /* same offsets as the original structure */
    struct Task *task;          /* 00: takes the place of the saved registers */
    u8 unused04[0x60];
    u32 state;                  /* 64 */
    OSThread *unused68;
    u32 id;                     /* 6c */
    u32 priority;               /* 70: smaller runs first */
    u32 unused74;
    OSThreadQueue *queue;       /* 78: queue it sleeps in */
    OSThread *prev, *next;      /* 7c, 80: in that queue */
    void *mutex;                /* 84 */
    u8 unused88[0x14];
    OSThreadQueue joinQueue;    /* 9c */
    u8 unusedA4[0x1c];
};
_Static_assert(sizeof(OSThread) == 0xc0, "OSThread is allocated by the game");

typedef struct Task {
    OSThread *os;               /* NULL: free entry */
    kthread_t *kos;
    void (*func)(void *);
    void *arg;
    u32 turn;                   /* order among ready threads of one priority */
    bool dying;
} Task;

extern u8 OSi_ThreadInfo[];     /* game data; the current thread is at +4 */

static Task sTask[MAX_TASKS];   /* [0]: main thread */
static OSThread sMainThread;
static OSThread *volatile sCurrent;
static u32 sTurn, sNextThreadId = 1;
static int sEvent;

static vu32 sVblank;            /* counted by the interrupt */
static u32 sServiced;           /* value of sVblank after the last picture */
static bool sInService;

/* Wakes every waiting thread; callable from interrupts and from any KOS thread. */
void dc_os_event(void) { genwait_wake_all(&sEvent); }

/* Interrupts must be off. ms = 0: no time limit. */
static void wait_event(u32 ms) { genwait_wait(&sEvent, "os event", ms); }

/* The task of the calling KOS thread, NULL for threads that are not game threads. */
static Task *this_task(void)
{
    kthread_t *t = thd_get_current();
    for (int i = 0; i < MAX_TASKS; i++) {
        if (sTask[i].os != NULL && sTask[i].kos == t) return &sTask[i];
    }
    return NULL;
}

static OSThread *pick_ready(void)
{
    Task *best = NULL;
    for (int i = 0; i < MAX_TASKS; i++) {
        Task *t = &sTask[i];
        if (t->os == NULL || t->os->state != THREAD_READY) continue;
        if (best == NULL || t->os->priority < best->os->priority ||
            (t->os->priority == best->os->priority && (s32)(t->turn - best->turn) < 0)) {
            best = t;
        }
    }
    return best != NULL ? best->os : NULL;
}

static void set_current(OSThread *t)
{
    sCurrent = t;
    if (t != NULL) ((OSThread **)OSi_ThreadInfo)[1] = t;
    dc_os_event();
}

static void make_ready(OSThread *t)
{
    if (t->state != THREAD_WAITING) return;
    t->state = THREAD_READY;
    t->task->turn = ++sTurn;
    if (sCurrent == NULL) set_current(pick_ready());
    else dc_os_event();         /* the running thread may be idle in OS_YieldThread */
}

static void leave(Task *t) __attribute__((noreturn));
static void service_vblank(void);

static bool vblank_due(const Task *t, u32 interval)
{
    return t == &sTask[0] && sVblank - sServiced >= interval && !sInService && !dc_frame_open;
}

/* Waits until it is this thread's turn. Interrupts are off. The main thread keeps the picture going
 * while no other thread needs the CPU. */
static void wait_turn(Task *t)
{
    while (sCurrent != t->os) {
        if (t->dying) leave(t);
        if (sCurrent == NULL && vblank_due(t, 1)) {
            sCurrent = t->os;
            service_vblank();
            if (t->os->state != THREAD_READY) set_current(pick_ready());
            continue;
        }
        wait_event(0);
    }
    if (t->dying) leave(t);
}

/* Gives the turn to the first ready thread and waits to get it back. Interrupts are off. */
static void reschedule(Task *t)
{
    OSThread *next = pick_ready();
    if (next != t->os) {
        set_current(next);
        wait_turn(t);
    }
}

/* For blocking work without game data: other game threads run between these two calls. Both do
 * nothing in threads that do not belong to the game. */
void dc_os_release(void)
{
    u32 old = irq_disable();
    Task *t = this_task();
    if (t != NULL && sCurrent == t->os) {
        t->os->state = THREAD_WAITING;
        set_current(pick_ready());
    }
    irq_restore(old);
}

void dc_os_acquire(void)
{
    u32 old = irq_disable();
    Task *t = this_task();
    if (t != NULL && sCurrent != t->os) {
        make_ready(t->os);
        wait_turn(t);
    }
    irq_restore(old);
}

/* Waits until *done is set by another thread, which must call dc_os_event afterwards. The main
 * thread shows a new picture from time to time, so that the loading screen moves. */
void dc_os_wait_done(volatile bool *done)
{
    Task *t = this_task();
    bool pictures = interrupts_on();
    dc_os_release();
    u32 old = irq_disable();
    while (!*done) {
        if (t != NULL && pictures && vblank_due(t, LOAD_FRAME_INTERVAL)) {
            irq_restore(old);
            dc_os_acquire();
            service_vblank();
            dc_os_release();
            irq_disable();
        } else {
            wait_event(0);
        }
    }
    irq_restore(old);
    dc_os_acquire();
}

/* A picture between file reads that did not have to wait. */
void dc_os_loading_tick(void)
{
    if (vblank_due(this_task(), LOAD_FRAME_INTERVAL) && interrupts_on()) service_vblank();
}

static void queue_remove(OSThread *t)
{
    OSThreadQueue *q = t->queue;
    if (q == NULL) return;
    if (t->prev != NULL) t->prev->next = t->next;
    else q->head = t->next;
    if (t->next != NULL) t->next->prev = t->prev;
    else q->tail = t->prev;
    t->queue = NULL;
    t->prev = t->next = NULL;
}

static void queue_insert(OSThreadQueue *q, OSThread *t)
{
    OSThread *after = q->tail;
    while (after != NULL && after->priority > t->priority) after = after->prev;
    t->queue = q;
    t->prev = after;
    t->next = after != NULL ? after->next : q->head;
    if (t->next != NULL) t->next->prev = t;
    else q->tail = t;
    if (after != NULL) after->next = t;
    else q->head = t;
}

static void wake_queue(OSThreadQueue *q)
{
    OSThread *t;
    while ((t = q->head) != NULL) {
        queue_remove(t);
        make_ready(t);
    }
}

/* Ends the calling thread. Interrupts are off. */
static void leave(Task *t)
{
    OSThread *os = t->os;
    if (!t->dying) thd_detach(thd_get_current()); /* otherwise OS_DestroyThread joins it */
    os->state = THREAD_TERMINATED;
    queue_remove(os);
    wake_queue(&os->joinQueue);
    t->os = NULL;
    if (sCurrent == os) set_current(pick_ready());
    dc_os_event();
    irq_enable();
    thd_exit(NULL);
}

static void *task_main(void *arg)
{
    Task *t = arg;
    irq_disable();
    wait_turn(t);
    irq_enable();
    t->func(t->arg);
    irq_disable();
    leave(t);
}

void OS_InitThread(void)
{
    if (sTask[0].os != NULL) return;
    sMainThread.task = &sTask[0];
    sMainThread.priority = 16;
    sMainThread.state = THREAD_READY;
    sTask[0].kos = thd_get_current();
    sTask[0].os = &sMainThread;
    set_current(&sMainThread);
}

/* The stack comes from the KOS heap: the stacks of the game (0x200 bytes) are too small here. */
void OS_CreateThread(OSThread *os, void (*func)(void *), u32 arg, u32 stack, u32 stackSize, u32 prio)
{
    kthread_attr_t attr = { .create_detached = false, .stack_size = TASK_STACK_SIZE,
                            .prio = PRIO_DEFAULT, .label = "game thread" };
    Task *t = NULL;
    (void)stack;
    if (stackSize > TASK_STACK_SIZE) attr.stack_size = stackSize;
    u32 old = irq_disable();
    for (int i = 1; i < MAX_TASKS && t == NULL; i++) {
        if (sTask[i].os == NULL) t = &sTask[i];
    }
    if (t == NULL) arch_panic("OS_CreateThread: too many threads");
    memset(os, 0, sizeof *os);
    os->task = t;
    os->id = sNextThreadId++;
    os->priority = prio;
    os->state = THREAD_WAITING;
    t->func = func;
    t->arg = (void *)arg;
    t->dying = false;
    t->os = os;
    t->kos = thd_create_ex(&attr, task_main, t);
    if (t->kos == NULL) arch_panic("OS_CreateThread: no memory");
    irq_restore(old);
}

void OS_DestroyThread(u8 *thread)
{
    OSThread *os = (OSThread *)thread;
    u32 old = irq_disable();
    Task *t = os->task;
    if (t == NULL || t->os != os || os->state == THREAD_TERMINATED) {
        irq_restore(old);
        return;
    }
    if (t == this_task()) leave(t);
    kthread_t *kos = t->kos;
    t->dying = true;            /* it ends at the call it is waiting in */
    os->state = THREAD_WAITING;
    dc_os_event();
    irq_restore(old);
    thd_join(kos, NULL);
}

s32 OS_IsThreadTerminated(u8 *thread) { return ((OSThread *)thread)->state == THREAD_TERMINATED; }
s32 OS_GetThreadPriority(u8 *thread) { return ((OSThread *)thread)->priority; }

BOOL OS_SetThreadPriority(OSThread *os, u32 prio)
{
    u32 old = irq_disable();
    if (os->priority != prio) {
        OSThreadQueue *q = os->queue;
        os->priority = prio;
        if (q != NULL) {
            queue_remove(os);
            queue_insert(q, os);
        }
    }
    irq_restore(old);
    return TRUE;
}

void OS_RescheduleThread(void)
{
    u32 old = irq_disable();
    Task *t = this_task();
    if (t != NULL && sCurrent == t->os) {
        OSThread *next = pick_ready();
        if (next != NULL && next->priority < t->os->priority) reschedule(t);
    }
    irq_restore(old);
}

void OS_YieldThread(void)
{
    Task *t = this_task();
    if (t == NULL) {
        thd_pass();
        return;
    }
    if (vblank_due(t, 1) && interrupts_on()) service_vblank();
    u32 old = irq_disable();
    t->turn = ++sTurn;
    if (pick_ready() != t->os) reschedule(t);
    else wait_event(2);         /* nobody else is ready: a polling loop */
    irq_restore(old);
}

void OS_SleepThread(OSThreadQueue *queue)
{
    u32 old = irq_disable();
    Task *t = this_task();
    if (t == NULL) {
        wait_event(1);
    } else {
        if (queue != NULL) queue_insert(queue, t->os);
        t->os->state = THREAD_WAITING;
        reschedule(t);
    }
    irq_restore(old);
}

void OS_WakeupThread(OSThreadQueue *queue)
{
    u32 old = irq_disable();
    wake_queue(queue);
    irq_restore(old);
    if (!irq_inside_int()) OS_RescheduleThread();
}

void OS_WakeupThreadDirect(u8 *thread)
{
    OSThread *os = (OSThread *)thread;
    u32 old = irq_disable();
    queue_remove(os);
    make_ready(os);
    irq_restore(old);
    if (!irq_inside_int()) OS_RescheduleThread();
}

void OS_Sleep(u32 msec)
{
    Task *t = this_task();
    u64 end = timer_ms_gettime64() + msec;
    dc_os_release();
    for (;;) {
        u64 now = timer_ms_gettime64();
        if (now >= end) break;
        if (vblank_due(t, 1) && interrupts_on()) {
            dc_os_acquire();
            service_vblank();
            dc_os_release();
        } else {
            u32 old = irq_disable();
            wait_event((u32)(end - now));
            irq_restore(old);
        }
    }
    dc_os_acquire();
}

/* --- mutexes and message queues -------------------------------------------------------------------- */

#define MUTEX_NORMAL 0x10

typedef struct {
    OSThreadQueue queue;
    OSThread *thread;
    u32 count : 24;
    u32 type : 8;
    u32 link[2];
} OSMutex;

static OSThread *self(void)
{
    Task *t = this_task();
    return t != NULL ? t->os : (OSThread *)thd_get_current();
}

void OS_InitMutex(OSMutex *m)
{
    memset(m, 0, sizeof *m);
}

BOOL OS_TryLockMutex(OSMutex *m)
{
    OSThread *me = self();
    u32 old = irq_disable();
    BOOL ok = m->type == 0 || m->thread == me;
    if (ok) {
        m->type = MUTEX_NORMAL;
        m->thread = me;
        m->count++;
    }
    irq_restore(old);
    return ok;
}

void OS_LockMutex(OSMutex *m)
{
    u32 old = irq_disable();
    while (!OS_TryLockMutex(m)) OS_SleepThread(&m->queue);
    irq_restore(old);
}

void OS_UnlockMutex(OSMutex *m)
{
    u32 old = irq_disable();
    if (m->type == MUTEX_NORMAL && m->thread == self() && --m->count == 0) {
        m->type = 0;
        m->thread = NULL;
        OS_WakeupThread(&m->queue);
    }
    irq_restore(old);
}

typedef struct {
    OSThreadQueue senders, receivers;
    void **array;
    s32 size, first, used;
} OSMessageQueue;
#define MESSAGE_BLOCK 1

void OS_InitMessageQueue(OSMessageQueue *mq, void **array, s32 size)
{
    memset(mq, 0, sizeof *mq);
    mq->array = array;
    mq->size = size;
}

BOOL OS_SendMessage(OSMessageQueue *mq, void *msg, s32 flags)
{
    u32 old = irq_disable();
    while (mq->used >= mq->size) {
        if (!(flags & MESSAGE_BLOCK)) {
            irq_restore(old);
            return FALSE;
        }
        OS_SleepThread(&mq->senders);
    }
    s32 i = mq->first + mq->used++;
    mq->array[i >= mq->size ? i - mq->size : i] = msg;
    OS_WakeupThread(&mq->receivers);
    irq_restore(old);
    return TRUE;
}

BOOL OS_ReceiveMessage(OSMessageQueue *mq, void **msg, s32 flags)
{
    u32 old = irq_disable();
    while (mq->used == 0) {
        if (!(flags & MESSAGE_BLOCK)) {
            irq_restore(old);
            return FALSE;
        }
        OS_SleepThread(&mq->receivers);
    }
    if (msg != NULL) *msg = mq->array[mq->first];
    if (++mq->first == mq->size) mq->first = 0;
    mq->used--;
    OS_WakeupThread(&mq->senders);
    irq_restore(old);
    return TRUE;
}

/* --- vblank ------------------------------------------------------------------------------------------- */

static void on_vblank(uint32_t code, void *data)
{
    (void)code;
    (void)data;
    SHARED32(0x02fffc3c)++;     /* the frame counter that game code reads directly */
    sVblank++;
    dc_os_event();
    thd_schedule(true);         /* now, not at the next timer tick */
}

/* Runs the game's vblank handler, shows the picture and does the work of one frame. The handler comes
 * first: it uploads the sprites, palettes and screens that belong to this picture. */
/* For tests: set the variable (play.py: poke) and the free memory goes to the console. */
vu32 dc_memory_report;

u32 dc_memory_free(void) { return _arch_mem_top - 65536 - (u32)sbrk(0); }

static void report_memory(void)
{
    dc_memory_report = 0;
    struct mallinfo m = mallinfo();
    dbglog(DBG_INFO, "free: main %lu KB + %u KB in pieces, video %lu KB, sound %lu KB\n", dc_memory_free() / 1024, m.fordblks / 1024,
           (u32)pvr_mem_available() / 1024, (u32)snd_mem_available() / 1024);
}

static void service_vblank(void)
{
    if (dc_memory_report) report_memory();
    if (sInService) return;
    sInService = true;
    u32 old = irq_disable();    /* the caller may hold the interrupt lock */
    irq_enable();
    REG16(0x04000006) = 0xc2;   /* line counter: in the blank, where the handlers wait for it */
    if ((sIrqMask & 1) && sIrqFunction[0] != NULL) sIrqFunction[0]();
    dc_frame_end();             /* returns after the next vertical blank */
    snd_vblank();
    input_poll();
    vmu_frame();
    voices_frame();
    notice_frame();
    sServiced = sVblank;
    irq_restore(old);
    sInService = false;
}

void OS_WaitVBlankIntr(void)
{
    Task *t = this_task();
    if (t == &sTask[0] || t == NULL) {
        service_vblank();
        OS_RescheduleThread();
        return;
    }
    u32 count = sVblank;
    dc_os_release();
    u32 old = irq_disable();
    while (sVblank == count) wait_event(0);
    irq_restore(old);
    dc_os_acquire();
}

/* Any interrupt ends this wait on the original; the callers poll a condition in a loop. */
void OS_WaitAnyIrq(void) { OS_YieldThread(); }

/* --- time ------------------------------------------------------------------------------------------------ */

/* Ticks of the original timer: 33.513982 MHz / 64 = 523655.97 Hz. */
u64 OS_GetTick(void) { return timer_us_gettime64() * 549093 >> 20; }

static u64 ticks_to_us(u64 ticks) { return ticks * 2002414 >> 20; }

void OS_InitTick(void) {}

void OS_SpinWaitSysCycles(s32 cycles)
{
    for (s32 ns = cycles * 30; ns > 0; ns -= 50000) timer_spin_delay_ns(ns > 50000 ? 50000 : ns);
}

/* Alarms: a KOS thread of high priority calls the handlers, so they interrupt game code like the timer
 * interrupt did. The game's alarm structure only identifies the alarm. */
typedef void (*AlarmHandler)(void *arg);

static struct {
    void *id;                   /* NULL: free entry */
    AlarmHandler handler;
    void *arg;
    u64 fire, period;           /* microseconds; period 0 = once */
} sAlarm[MAX_ALARMS];
static int sAlarmChanged;
static bool sAlarmReady;

static void *alarm_thread(void *unused)
{
    (void)unused;
    irq_disable();
    for (;;) {
        u64 now = timer_us_gettime64();
        u32 wait = 0;
        for (int i = 0; i < MAX_ALARMS; i++) {
            if (sAlarm[i].id == NULL) continue;
            if (sAlarm[i].fire <= now) {
                AlarmHandler fn = sAlarm[i].handler;
                void *arg = sAlarm[i].arg;
                if (sAlarm[i].period != 0) sAlarm[i].fire += sAlarm[i].period;
                else sAlarm[i].id = NULL;
                irq_enable();
                fn(arg);
                irq_disable();
                wait = 0;
                i = -1;         /* the table may have changed */
                now = timer_us_gettime64();
                continue;
            }
            u64 left = (sAlarm[i].fire - now + 999) / 1000;
            u32 ms = left > 60000 ? 60000 : (u32)left;
            if (wait == 0 || ms < wait) wait = ms;
        }
        genwait_wait(&sAlarmChanged, "alarm", wait);
    }
    return NULL;
}

void OS_InitAlarm(void)
{
    if (sAlarmReady) return;
    sAlarmReady = true;
    kthread_attr_t attr = { .create_detached = true, .stack_size = 0x4000, .prio = 2, .label = "alarms" };
    if (thd_create_ex(&attr, alarm_thread, NULL) == NULL) arch_panic("OS_InitAlarm: no memory");
}

static int find_alarm(const void *id)
{
    for (int i = 0; i < MAX_ALARMS; i++) {
        if (sAlarm[i].id == id) return i;
    }
    return -1;
}

void OS_CancelAlarm(void *alarm)
{
    u32 old = irq_disable();
    int i = find_alarm(alarm);
    if (i >= 0) sAlarm[i].id = NULL;
    irq_restore(old);
}

void OS_CreateAlarm(void *alarm) { OS_CancelAlarm(alarm); }

static void set_alarm(void *alarm, u64 start, u64 period, AlarmHandler handler, void *arg)
{
    u32 old = irq_disable();
    int i = find_alarm(alarm);
    if (i < 0) i = find_alarm(NULL);
    if (i < 0) arch_panic("OS_SetAlarm: too many alarms");
    sAlarm[i].id = alarm;
    sAlarm[i].handler = handler;
    sAlarm[i].arg = arg;
    sAlarm[i].fire = ticks_to_us(start);
    sAlarm[i].period = period != 0 ? ticks_to_us(period) + (ticks_to_us(period) == 0) : 0;
    genwait_wake_all(&sAlarmChanged);
    irq_restore(old);
}

void OS_SetAlarm(void *alarm, u64 ticks, AlarmHandler handler, void *arg)
{
    set_alarm(alarm, OS_GetTick() + ticks, 0, handler, arg);
}

void OS_SetPeriodicAlarm(void *alarm, u64 start, u64 period, AlarmHandler handler, void *arg)
{
    set_alarm(alarm, start, period, handler, arg);
}

/* --- arenas and the heap of the start-up code ----------------------------------------------------------- */

#define NUM_ARENAS 9
static u32 sArenaLo[NUM_ARENAS], sArenaHi[NUM_ARENAS];

/* The former fast memories are only used by the movie decoder and are allocated on first use. */
static void open_arena(s32 id)
{
    u32 size = id == 3 ? ITCM_ARENA_SIZE : id == 4 ? DTCM_ARENA_SIZE : 0;
    if (size != 0 && sArenaHi[id] == 0) {
        void *p = memalign(32, size);
        if (p == NULL) return;
        sArenaLo[id] = (u32)p;
        sArenaHi[id] = (u32)p + size;
    }
}

u32 OS_GetArenaLo(s32 id) { open_arena(id); return sArenaLo[id]; }
u32 OS_GetArenaHi(s32 id) { open_arena(id); return sArenaHi[id]; }
void OS_SetArenaLo(s32 id, u32 value) { sArenaLo[id] = value; }
void OS_SetArenaHi(s32 id, u32 value) { sArenaHi[id] = value; }

/* The start-up code creates one heap and takes one block for the game's own heaps, which is never
 * freed: a pointer that moves up is enough. */
#define MAX_HEAPS 4
static struct { u32 next, end; } sHeap[MAX_HEAPS];
static s32 sNumHeaps, sCurrentHeap = -1;

static u32 align32(u32 v) { return (v + 31) & ~31u; }

void *OS_InitAlloc(u32 arena, void *lo, void *hi, s32 maxHeaps)
{
    (void)arena;
    (void)hi;
    (void)maxHeaps;
    sNumHeaps = 0;
    sCurrentHeap = -1;
    return (void *)align32((u32)lo);
}

s32 OS_CreateHeap(u32 arena, void *start, void *end)
{
    (void)arena;
    if (sNumHeaps == MAX_HEAPS) return -1;
    sHeap[sNumHeaps].next = align32((u32)start);
    sHeap[sNumHeaps].end = (u32)end & ~31u;
    return sNumHeaps++;
}

s32 OS_SetCurrentHeap(s32 arena, s32 heap)
{
    s32 old = sCurrentHeap;
    (void)arena;
    sCurrentHeap = heap;
    return old;
}

void *OS_AllocFromHeap(u32 arena, s32 heap, s32 size)
{
    (void)arena;
    if (heap < 0) heap = sCurrentHeap;
    if (heap < 0 || heap >= sNumHeaps || size < 0) return NULL;
    u32 p = sHeap[heap].next;
    if (align32(size) > sHeap[heap].end - p) return NULL;
    sHeap[heap].next = p + align32(size);
    return (void *)p;
}

/* --- caches: the PVR and the sound chip never read memory that the game flushes with these -------------- */

void DC_StoreAll(void) {}
void DC_FlushAll(void) {}
void DC_InvalidateRange(void *addr, u32 size) { (void)addr; (void)size; }
void DC_StoreRange(void *addr, u32 size) { (void)addr; (void)size; }
void DC_FlushRange(void *addr, u32 size) { (void)addr; (void)size; }
void DC_WaitWriteBufferEmpty(void) {}

/* --- console ------------------------------------------------------------------------------------------------ */

typedef struct {
    u8 language, favoriteColor, birthMonth, birthDay;
    u16 nickName[11];
    u16 nickNameLength;
    u16 comment[27];
    u16 commentLength;
} OSOwnerInfo;
_Static_assert(sizeof(OSOwnerInfo) == 0x54, "OSOwnerInfo is allocated by the game");

/* Language numbers of the original: 0 Japanese, 1 English, 2 French, 3 German, 4 Italian, 5 Spanish.
 * The European game has no Japanese text and uses English for it. */
static u8 system_language(void)
{
    static const u8 kLanguage[] = {
        [FLASHROM_LANG_JAPANESE] = 1, [FLASHROM_LANG_ENGLISH] = 1, [FLASHROM_LANG_GERMAN] = 3,
        [FLASHROM_LANG_FRENCH] = 2, [FLASHROM_LANG_SPANISH] = 5, [FLASHROM_LANG_ITALIAN] = 4,
    };
    flashrom_syscfg_t cfg;
    u8 block[64];
    char factory[5];            /* region, language and TV standard as digits */
    int start, size, code = -1;
    if (flashrom_get_syscfg(&cfg) >= 0) {
        code = cfg.language;
    } else if (flashrom_info(FLASHROM_PT_BLOCK_1, &start, &size) >= 0
               && flashrom_read(start + (int)sizeof block, block, sizeof block) >= 0
               && (block[0] | block[1] << 8) == FLASHROM_B1_SYSCFG) {
        /* The search of KallistiOS leaves out the first block after the header of the partition, where
         * the settings are when they were stored only once. */
        code = block[7];
    } else if (flashrom_info(FLASHROM_PT_SYSTEM, &start, &size) == 0 && flashrom_read(start, factory, sizeof factory) >= 0) {
        code = factory[3] - '0';        /* nothing has been set in the console's menu yet */
    }
    return code >= 0 && code < (int)sizeof kLanguage ? kLanguage[code] : 1;
}

void OS_GetOwnerInfo(OSOwnerInfo *info)
{
    static const char kName[] = "Player";
    static u8 language;         /* 0: not read yet; reading the flash ROM is slow */
    if (language == 0) language = system_language();
    memset(info, 0, sizeof *info);
    info->language = language;
    info->birthMonth = 1;
    info->birthDay = 1;
    for (u32 i = 0; i < sizeof kName - 1; i++) info->nickName[i] = kName[i];
    info->nickNameLength = sizeof kName - 1;
}

/* Retail console started from a card. */
u32 OS_GetConsoleType(void) { return 0x80000001; }

s32 OS_GetLockID(void)
{
    static s32 next = 0x40;
    return next < 0x70 ? next++ : -3;
}

void OSi_ReferSymbol(void *symbol) { (void)symbol; }

void OS_Init(void)
{
    if (sArenaHi[0] != 0) return;
    void *arena = memalign(32, MAIN_ARENA_SIZE);
    if (arena == NULL) arch_panic("OS_Init: no memory for the main arena");
    memset(arena, 0, MAIN_ARENA_SIZE);
    sArenaLo[0] = (u32)arena;
    sArenaHi[0] = (u32)arena + MAIN_ARENA_SIZE;
    SHARED16(0x02fffc40) = 1;   /* boot type: from the game card, not a download-play client */
    REG16(0x04000006) = 0xc2;
    vblank_handler_add(on_vblank, NULL);
    OS_InitThread();
    OS_InitAlarm();
}

/* --- restart -------------------------------------------------------------------------------------------------- */

/* The program is loaded again from the disc, without the way through the console's start-up. Two words
 * below the program, where the loader of the disc used to be, say that this was the case. */
#define RESTART_MARK ((vu32 *)0xac00fff0)
#define RESTART_MAGIC 0x52535431u

static void restart(void) __attribute__((noreturn));
static void restart(void)
{
    DcFile f;
    snd_halt();
    if (sArenaHi[0] != 0 && dc_file_open(&f, "program.bin") && f.size <= MAIN_ARENA_SIZE) {
        void *image = (void *)(sArenaHi[0] - MAIN_ARENA_SIZE);
        if (dc_file_read_last(&f, image)) {
            RESTART_MARK[0] = RESTART_MAGIC;
            RESTART_MARK[1] = ~RESTART_MAGIC;
            arch_exec(image, (f.size + 3) & ~3u);
        }
    }
    arch_reboot();
}

/* True once after a restart. */
bool dc_was_restarted(void)
{
    bool yes = RESTART_MARK[0] == RESTART_MAGIC && RESTART_MARK[1] == ~RESTART_MAGIC;
    RESTART_MARK[0] = 0;
    return yes;
}

void dc_soft_reset(void)
{
    bool leave = notice_at_title();
    notice_finish_saving();
    if (!leave) restart();
    snd_halt();
    arch_set_exit_path(ARCH_EXIT_MENU);
    arch_exit();
    for (;;) {}
}

/* The original reloads the program from the card. */
void OS_ResetSystem(s32 parameter)
{
    (void)parameter;
    dbglog(DBG_INFO, "OS_ResetSystem called from %p\n", __builtin_return_address(0));
    notice_finish_saving();
    restart();
}

void OS_Terminate(void)
{
    dbglog(DBG_CRITICAL, "OS_Terminate called from %p\n", __builtin_return_address(0));
    arch_abort();
}

/* --- text ------------------------------------------------------------------------------------------------------ */

int OS_SPrintf(char *dst, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vsprintf(dst, fmt, ap);
    va_end(ap);
    return n;
}

int OS_SNPrintf(char *dst, u32 size, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(dst, size, fmt, ap);
    va_end(ap);
    return n;
}
