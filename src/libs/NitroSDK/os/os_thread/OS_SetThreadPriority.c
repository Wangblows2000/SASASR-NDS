#include <nitro/types.h>
#include "w49/thread.h"

extern W49Thread OSi_IdleThread;
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OSi_InsertThreadToList(W49Thread *thread);
void OSi_RescheduleThread(void);

#pragma thumb on

BOOL OS_SetThreadPriority(W49Thread *thread, u32 prio) {
    W49Thread *t = OSi_SystemCallbackInSwitchThread.info.list;
    W49Thread *prev = 0;
    u32 enabled = OS_DisableInterrupts();
    while (t && t != thread) {
        prev = t;
        t = t->next;
    }
    if (!t || t == &OSi_IdleThread) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    if (t->priority != prio) {
        if (!prev) {
            OSi_SystemCallbackInSwitchThread.info.list = thread->next;
        } else {
            prev->next = thread->next;
        }
        thread->priority = prio;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset
