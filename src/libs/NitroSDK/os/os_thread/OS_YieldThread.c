#include <nitro/types.h>
#include "w49/thread.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OSi_RescheduleThread(void);

#pragma thumb on

void OS_YieldThread(void) {
    W49Thread *lastSame;
    s32 count;
    W49Thread *cur;
    W49Thread *prevOfCur;
    W49Thread *t;
    W49Thread *prev;
    u32 enabled;
    cur = OSi_SystemCallbackInSwitchThread.info.current;
    prevOfCur = 0;
    lastSame = 0;
    count = 0;
    enabled = OS_DisableInterrupts();
    t = OSi_SystemCallbackInSwitchThread.info.list;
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
        OSi_SystemCallbackInSwitchThread.info.list = cur->next;
    } else {
        prevOfCur->next = cur->next;
    }
    cur->next = lastSame->next;
    lastSame->next = cur;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
