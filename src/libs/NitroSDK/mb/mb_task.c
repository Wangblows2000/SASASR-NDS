#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_task.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct UnkWorker_020d4724 UnkWorker_020d4724;

struct UnkWorker_020d4724 {
    u8 thread[0xc0];
    MBiTaskInfo *volatile head;   /* 0xc0 */
    MBiTaskInfo end;              /* 0xc4 */
};

#pragma thumb on

#define MAX(a, b) ((a) < (b) ? (b) : (a))

void MBi_TaskThread(UnkWorker_020d45d0 *t) {
    for (;;) {
        u32 en = OS_DisableInterrupts();
        UnkMsg_020d45d0 *m;
        void (*done)(UnkMsg_020d45d0 *);
        u32 cur;
        u32 prio;

        while (t->head == NULL) {
            OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)t, 0);
            OS_SleepThread((s32)NULL);
        }
        m = t->head;
        t->head = t->head->next;
        OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)t, m->flags >> 1);
        OS_RestoreInterrupts(en);
        if (m->exec) {
            m->exec(m);
        }
        en = OS_DisableInterrupts();
        done = m->done;
        cur = OS_GetThreadPriority((u8 *)t);
        prio = (t->head == NULL) ? 0 : MAX(cur, t->head->flags >> 1);
        if (prio != cur) {
            OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)t, prio);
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

void MBi_InitTaskThread(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)sTaskWork_mb_task;
    if (t1 == 0) {
        *(u32 *)sTaskWork_mb_task = p0;
        ((s32 (*)())MBi_InitTaskInfo)(((u8 *)p0 + 0xc4), t1);
        *(u32 *)((u8 *)p0 + 0xc0) = 0;
        OS_CreateThread((OSThread *)p0, (u32)MBi_TaskThread, p0, ((s32)((u8 *)p0 + 0xe4) + ((s32)((u8 *)p1 + -0xe4) & ~3)), ((s32)((u8 *)p1 + -0xe4) & ~3), 0);
        OS_WakeupThreadDirect((u8 *)p0);
    }
    OS_RestoreInterrupts(t0);
}

s32 MBi_IsTaskAvailable(void) {
    if (*(u32 *)sTaskWork_mb_task != 0) {
        return 1;
    }
    return 0;
}

void MBi_InitTaskInfo(s32 p0) {
    MI_CpuFill8((void *)p0, 0, 0x20);
}

BOOL MBi_IsTaskBusy(MBiTaskInfo *p) {
    if (p->busy)
        return TRUE;
    return FALSE;
}

void MBi_SetTask(MBiTaskInfo *m, void (*exec)(MBiTaskInfo *), void (*done)(MBiTaskInfo *), u32 prio) {
    UnkWorker_020d4724 *t = (*(UnkWorker_020d4724 * *)sTaskWork_mb_task);
    u32 en;

    if (!MBi_IsTaskAvailable() || m->busy) {
        return;
    }
    if (prio > 0x1f) {
        u32 cur = OS_GetThreadPriority((u8 *)t);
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
    m->priority = prio;
    m->task = exec;
    m->callback = done;
    if (t->head == NULL) {
        if (m == &t->end) {
            (*(UnkWorker_020d4724 * *)sTaskWork_mb_task) = NULL;
        }
        t->head = m;
        OS_WakeupThreadDirect((u8 *)t);
    } else {
        MBiTaskInfo *q = t->head;
        if (m == &t->end) {
            while (q->next) {
                q = q->next;
            }
            q->next = m;
            (*(UnkWorker_020d4724 * *)sTaskWork_mb_task) = NULL;
        } else if (q->priority > prio) {
            t->head = m;
            m->next = q;
        } else {
            MBiTaskInfo *next;
            while ((next = q->next) != NULL && next->priority <= prio) {
                q = next;
            }
            m->next = next;
            q->next = m;
        }
    }
    OS_RestoreInterrupts(en);
}

void MBi_EndTaskThread(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = MBi_IsTaskAvailable();
    if (t1 != 0) {
        MBi_SetTask((MBiTaskInfo *)(*(u32 *)sTaskWork_mb_task + 0xc4), 0, p0, 0);
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

