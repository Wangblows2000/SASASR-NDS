#include <nitro/types.h>
#include "w49/thread.h"

u32 OS_GetProcMode(void);
W49Thread *OS_SelectThread(void);
BOOL OS_SaveContext(W49Thread *t);
void OS_LoadContext(W49Thread *t);

#pragma thumb on

void OSi_RescheduleThread(void) {
    W49Thread *cur;
    W49Thread *next;
    W49ThreadInfo *info;
    if (OSi_SystemCallbackInSwitchThread.rescheduleCount != 0) {
        return;
    }
    info = &OSi_ThreadInfo;
    if (OSi_SystemCallbackInSwitchThread.info.irqDepth != 0 || OS_GetProcMode() == 0x12) {
        info->isNeedRescheduling = TRUE;
        return;
    }
    cur = *OSi_SystemCallbackInSwitchThread.currentPtr;
    next = OS_SelectThread();
    if (cur == next || !next) {
        return;
    }
    if (cur->state != 2 && OS_SaveContext(cur)) {
        return;
    }
    if (OSi_SystemCallbackInSwitchThread.switchCallback) {
        OSi_SystemCallbackInSwitchThread.switchCallback(cur, next);
    }
    if (info->switchCallback) {
        info->switchCallback(cur, next);
    }
    OSi_SystemCallbackInSwitchThread.info.current = next;
    OS_LoadContext(next);
}

#pragma thumb reset
