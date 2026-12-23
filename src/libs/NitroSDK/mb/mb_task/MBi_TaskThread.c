#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMsg_020d45d0 {
    struct UnkMsg_020d45d0 *next;                 /* 0x0 */
    u32 flags;                                    /* 0x4 */
    void (*exec)(struct UnkMsg_020d45d0 *m);      /* 0x8 */
    void (*done)(struct UnkMsg_020d45d0 *m);      /* 0xc */
} UnkMsg_020d45d0;

typedef struct UnkWorker_020d45d0 {
    u8 thread[0xc0];
    UnkMsg_020d45d0 *volatile head;   /* 0xc0 */
    UnkMsg_020d45d0 end;              /* 0xc4 */
} UnkWorker_020d45d0;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_SetThreadPriority(UnkWorker_020d45d0 *t, u32 prio);
void OS_SleepThread(void *q);
u32 OS_GetThreadPriority(UnkWorker_020d45d0 *t);
void OS_ExitThread(void);

#define MAX(a, b) ((a) < (b) ? (b) : (a))

void MBi_TaskThread(UnkWorker_020d45d0 *t) {
    for (;;) {
        u32 en = OS_DisableInterrupts();
        UnkMsg_020d45d0 *m;
        void (*done)(UnkMsg_020d45d0 *);
        u32 cur;
        u32 prio;

        while (t->head == NULL) {
            OS_SetThreadPriority(t, 0);
            OS_SleepThread(NULL);
        }
        m = t->head;
        t->head = t->head->next;
        OS_SetThreadPriority(t, m->flags >> 1);
        OS_RestoreInterrupts(en);
        if (m->exec) {
            m->exec(m);
        }
        en = OS_DisableInterrupts();
        done = m->done;
        cur = OS_GetThreadPriority(t);
        prio = (t->head == NULL) ? 0 : MAX(cur, t->head->flags >> 1);
        if (prio != cur) {
            OS_SetThreadPriority(t, prio);
        }
        m->next = NULL;
        m->flags &= ~1;
        if (done) {
            done(m);
        }
        if (m == &t->end) {
            break;
        }
        OS_RestoreInterrupts(en);
    }
    OS_ExitThread();
}

#pragma thumb reset
