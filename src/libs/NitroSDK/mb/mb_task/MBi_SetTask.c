#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMsg_020d4724 {
    struct UnkMsg_020d4724 *next;                 /* 0x0 */
    u32 busy : 1;                                 /* 0x4 */
    u32 prio : 31;
    void (*exec)(struct UnkMsg_020d4724 *m);      /* 0x8 */
    void (*done)(struct UnkMsg_020d4724 *m);      /* 0xc */
} UnkMsg_020d4724;

typedef struct UnkWorker_020d4724 {
    u8 thread[0xc0];
    UnkMsg_020d4724 *volatile head;   /* 0xc0 */
    UnkMsg_020d4724 end;              /* 0xc4 */
} UnkWorker_020d4724;

extern UnkWorker_020d4724 *sTaskWork_mb_task;

BOOL MBi_IsTaskAvailable(void);
u32 OS_GetThreadPriority(UnkWorker_020d4724 *t);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void OS_WakeupThreadDirect(UnkWorker_020d4724 *t);

void MBi_SetTask(UnkMsg_020d4724 *m, void (*exec)(UnkMsg_020d4724 *), void (*done)(UnkMsg_020d4724 *), u32 prio) {
    UnkWorker_020d4724 *t = sTaskWork_mb_task;
    u32 en;

    if (!MBi_IsTaskAvailable() || m->busy) {
        return;
    }
    if (prio > 0x1f) {
        u32 cur = OS_GetThreadPriority(t);
        if (prio == 0x20) {
            prio = cur - 1;
            if (cur == 0) {
                prio = 0;
            }
        } else if (prio == 0x21) {
            prio = cur + 1;
            if (cur >= 0x1f) {
                prio = 0x1f;
            }
        } else if (prio == 0x22) {
            prio = cur;
        } else {
            prio = 0x1f;
        }
    }
    en = OS_DisableInterrupts();
    m->busy = 1;
    m->prio = prio;
    m->exec = exec;
    m->done = done;
    if (t->head == NULL) {
        if (m == &t->end) {
            sTaskWork_mb_task = NULL;
        }
        t->head = m;
        OS_WakeupThreadDirect(t);
    } else {
        UnkMsg_020d4724 *q = t->head;
        if (m == &t->end) {
            while (q->next) {
                q = q->next;
            }
            q->next = m;
            sTaskWork_mb_task = NULL;
        } else if (q->prio > prio) {
            t->head = m;
            m->next = q;
        } else {
            UnkMsg_020d4724 *next;
            while ((next = q->next) != NULL && next->prio <= prio) {
                q = next;
            }
            m->next = next;
            q->next = m;
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
